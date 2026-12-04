#include "SyncRenderWorldSystem.hpp"

#include <cassert>
#include <Core/Logger.hpp>
#include "Renderer/RenderManager.hpp"
#include "Components/CameraComponent.hpp"
#include "Components/MeshComponent.hpp"
#include "Components/TransformComponent.hpp"

namespace Bonsai
{
    SyncRenderWorldSystem::SyncRenderWorldSystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "renderManager was null!");
    }

    void SyncRenderWorldSystem::Run([[maybe_unused]] double deltaTime, entt::registry& registry)
    {
        // Get the render world
        RenderWorld& renderWorld = _renderManager->GetRenderWorld();        

        // Get window aspect ratio
        Extent2D const windowResolution = _renderManager->GetWindowResolution();
        float const aspectRatio = static_cast<float>(windowResolution.width) / static_cast<float>(windowResolution.height);

        // Get relevant ECS views
        auto const& cameraView = registry.view<TransformComponent, CameraComponent>();
        auto const& renderObjectView = registry.view<TransformComponent, MeshComponent>();

        // Sync geometry cache
        for (auto const& [ entity, _, meshComponent ] : renderObjectView.each())
        {
            // Get mesh and buffers
            auto const mesh = meshComponent.meshHandle.Get();
            auto const& subMeshes = mesh->GetSubmeshes();
            auto const& materials = mesh->GetMaterials();

            // Check if mesh already exists in the render world geometry cache
            auto const iter = renderWorld.geometryCache.find(meshComponent.meshHandle);
            if (iter == renderWorld.geometryCache.end())
            {
                // Create new geometry entry in render world
                MeshId const meshId = renderWorld.renderMeshes.size();
                renderWorld.geometryCache.insert({ meshComponent.meshHandle, meshId });

                RenderMesh renderMesh{};
                renderMesh.subMeshOffset = renderWorld.subMeshes.size();
                renderMesh.subMeshCount = subMeshes.size();
                renderMesh.materialOffset = renderWorld.materials.size();
                renderMesh.materialCount = materials.size();
                renderMesh.vertexBuffer = nullptr;
                renderMesh.indexBuffer = nullptr;

                Shader::Mesh meshData{};
                meshData.subMeshOffset = renderMesh.subMeshOffset;
                meshData.materialOffset = renderMesh.materialOffset;

                renderWorld.renderMeshes.emplace_back(renderMesh);
                renderWorld.meshes.emplace_back(meshData);
                renderWorld.subMeshes.resize(renderWorld.subMeshes.size() + subMeshes.size());
                renderWorld.materials.resize(renderWorld.materials.size() + materials.size());
                SPDLOG_TRACE("Added entry to geometry cache (asset id: {} | mesh id: {})", meshComponent.meshHandle.GetAssetId(), meshId);
            }

            // Check if mesh is dirty
            if (!mesh->GetDirtyFlag()) {
                continue;
            }

            // Write to geometry cache
            // TODO(nemjit001): Handle changed submesh or material counts
            MeshId const meshId = renderWorld.geometryCache.at(meshComponent.meshHandle);
            RenderMesh& renderMesh = renderWorld.renderMeshes[meshId];
            Shader::Mesh& meshData = renderWorld.meshes[meshId];
            meshData.subMeshOffset = renderMesh.subMeshOffset;
            meshData.materialOffset = renderMesh.materialOffset;

            for (size_t i = 0; i < subMeshes.size(); i++)
            {
                SubMesh const& subMesh = subMeshes[i];

                MeshId const subMeshId = renderMesh.subMeshOffset + i;
                Shader::SubMesh& subMeshData = renderWorld.subMeshes[subMeshId];
                subMeshData.materialId = subMesh.materialId;
                subMeshData.vertexOffset = subMesh.vertexOffset;
                subMeshData.indexOffset = subMesh.indexOffset;
                subMeshData.vertexCount = subMesh.vertexCount;
                subMeshData.indexCount = subMesh.indexCount;
            }

            // TODO(nemjit001): Handle material changes in material cache based on dirty flags
            for (size_t i = 0; i < materials.size(); i++)
            {
                auto const material = materials[i].Get();

                // TODO(nemjit001): Read texture bindings from texture & sampler caches using texture handles
                MaterialId const materialId = renderMesh.materialOffset + i;
                Shader::Material& materialData = renderWorld.materials[materialId];
                materialData.albedo = material->GetAlbedoValue();
                materialData.metallic = material->GetMetallicValue();
                materialData.roughness = material->GetRoughnessValue();
                materialData.albedoMap = Shader::TextureBinding{ Shader::UNUSED_RESOURCE_ID, Shader::UNUSED_RESOURCE_ID };
                materialData.normalMap = Shader::TextureBinding{ Shader::UNUSED_RESOURCE_ID, Shader::UNUSED_RESOURCE_ID };
                materialData.metallicMap = Shader::TextureBinding{ Shader::UNUSED_RESOURCE_ID, Shader::UNUSED_RESOURCE_ID };
                materialData.roughnessMap = Shader::TextureBinding{ Shader::UNUSED_RESOURCE_ID, Shader::UNUSED_RESOURCE_ID };
            }
        }

        // Sync cameras
        for (auto const& [ entity, transformComponent, cameraComponent ] : cameraView.each())
        {
            // Check if camera entity already exists in the render world
            auto const iter = renderWorld.entityToCamera.find(entity);
            if (iter == renderWorld.entityToCamera.end())
            {
                // Create camera entity in render world
                CameraId const cameraId = renderWorld.cameras.size();
                renderWorld.entityToCamera.insert({ entity, cameraId });

                Shader::Camera camera{};
                camera.viewProjectMatrix = glm::identity<glm::mat4>();

                renderWorld.cameras.emplace_back(camera);
                SPDLOG_TRACE("Added camera to render world (entity: {} | camera id: {})", entt::to_integral(entity), cameraId);
            }

            // Update camera aspect ratio
            cameraComponent.camera.SetAspectRatio(aspectRatio);

            // Get camera matrices
            glm::mat4 const viewMatrix = glm::inverse(transformComponent.GetMatrix());
            glm::mat4 const projectionMatrix = cameraComponent.camera.GetProjectionMatrix();

            // Write camera data to render world at camera Id
            CameraId const cameraId = renderWorld.entityToCamera.at(entity);
            Shader::Camera& cameraData = renderWorld.cameras[cameraId];
            cameraData.viewProjectMatrix = projectionMatrix * viewMatrix;
        }

        // Sync render objects
        for (auto const& [ entity, transformComponent, meshComponent ] : renderObjectView.each())
        {
            // Check if render object entity already exists in the render world
            auto const iter = renderWorld.entityToRenderObject.find(entity);
            if (iter == renderWorld.entityToRenderObject.end())
            {
                // Create render object entity in render world
                RenderObjectId const renderObjectId = renderWorld.renderObjects.size();
                renderWorld.entityToRenderObject.insert({ entity, renderObjectId });

                Shader::RenderObject renderObject{};
                renderObject.modelMatrix = glm::identity<glm::mat4>();
                renderObject.normalMatrix = glm::identity<glm::mat4>();

                renderWorld.renderObjects.emplace_back(renderObject);
                SPDLOG_TRACE("Added render object to render world (entity: {} | render object id: {})", entt::to_integral(entity), renderObjectId);
            }

            // Write render transform to render world at object Id
            RenderObjectId const renderObjectId = renderWorld.entityToRenderObject.at(entity);
            Shader::RenderObject& renderObjectData = renderWorld.renderObjects[renderObjectId];
            renderObjectData.modelMatrix = transformComponent.GetMatrix();
            renderObjectData.normalMatrix = glm::inverse(glm::transpose(glm::mat3(renderObjectData.modelMatrix)));
        }
    }
} // namespace Bonsai
