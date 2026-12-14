#include "MeshComponent.hpp"

#include <Core/Logger.hpp>
#include "Renderer/RenderManager.hpp"
#include "Scene/SceneManager.hpp"
#include "Services/ServiceLocator.hpp"

namespace Bonsai
{
    RenderObjectId MeshComponent::GetRenderObjectId() const
    {
        return _renderObjectId;
    }

    MeshId MeshComponent::GetMeshId() const
    {
        return _meshId;
    }
    
    MaterialId MeshComponent::GetMaterialId(SubMeshId const& subMeshId) const
    {
        if (!_meshHandle.IsValid()) {
            return INVALID_MATERIAL_ID;
        }

        auto const& subMeshes = _meshHandle->GetSubmeshes();
        if (subMeshId >= subMeshes.size()) {
            return INVALID_MATERIAL_ID;
        }

        return _materialIds[subMeshes[subMeshId].materialId];
    }
    
    AssetHandle<Mesh> const& MeshComponent::GetMeshHandle() const
    {
        return _meshHandle;
    }

    void MeshComponent::on_construct(entt::registry& registry, entt::entity const& entity)
    {
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        SceneManager* sceneManager = ServiceLocator::GetSceneManager();
        MeshComponent& meshComponent = registry.get<MeshComponent>(entity);

        // Get mesh from mesh handle
        auto const mesh = meshComponent._meshHandle.Get();
        if (!meshComponent._meshHandle.IsValid())
        {
            SPDLOG_WARN("Created MeshComponent with invalid mesh handle!");
            return;
        }

        // Register render object in render world
        auto& renderWorld = sceneManager->GetActiveScene().GetRenderWorld();
        meshComponent._renderObjectId = renderWorld.AddRenderObject(entity);

        // Register mesh handle with geometry cache
        auto& geometryCache = renderManager->GetGeometryCache();
        meshComponent._meshId = geometryCache.AddMesh(meshComponent._meshHandle);

        // Register materials and textures with material and texture caches
        auto& materialCache = renderManager->GetMaterialCache();
        auto& textureCache = renderManager->GetTextureCache();

        auto const& materials = mesh->GetMaterials();
        size_t const materialCount = materials.size();
        meshComponent._materialHandles.resize(materialCount);
        meshComponent._materialIds.resize(materialCount);
        for (size_t i = 0; i < materialCount; i++)
        {
            AssetHandle<Material> const& materialHandle = materials[i];
            MaterialId const materialId = materialCache.AddMaterial(materialHandle);

            meshComponent._materialHandles[i] = materialHandle;
            meshComponent._materialIds[i] = materialId;

            auto const material = materialHandle.Get();
            RegisterTexture(materialCache, textureCache, materialId, material.get(), MaterialTextureSlot::AlbedoMap);
            RegisterTexture(materialCache, textureCache, materialId, material.get(), MaterialTextureSlot::NormalMap);
            RegisterTexture(materialCache, textureCache, materialId, material.get(), MaterialTextureSlot::MetallicMap);
            RegisterTexture(materialCache, textureCache, materialId, material.get(), MaterialTextureSlot::RoughnessMap);
        }
  
        // Register material ids with sub-meshes
        auto const& subMeshes = mesh->GetSubmeshes();
        size_t const subMeshCount = subMeshes.size();
        for (size_t i = 0; i < subMeshCount; i++)
        {
            SubMesh const& subMesh = subMeshes[i];
            SubMeshId const subMeshId = static_cast<SubMeshId>(i);
            geometryCache.SetSubMeshMaterialId(meshComponent._meshId, subMeshId, meshComponent._materialIds[subMesh.materialId]);
        }

        SPDLOG_TRACE("Constructed MeshComponent");
    }

    void MeshComponent::on_destroy(entt::registry& registry, entt::entity const& entity)
    {
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        SceneManager* sceneManager = ServiceLocator::GetSceneManager();
        MeshComponent const& meshComponent = registry.get<MeshComponent>(entity);

        // Remove render object from render world
        auto& renderWorld = sceneManager->GetActiveScene().GetRenderWorld();
        renderWorld.RemoveRenderObject(entity);

        // Remove mesh handle from geometry cache
        auto& geometryCache = renderManager->GetGeometryCache();
        geometryCache.RemoveMesh(meshComponent._meshHandle);

        // Remove materials and textures from material and texture caches
        auto& materialCache = renderManager->GetMaterialCache();
        auto& textureCache = renderManager->GetTextureCache();
        size_t const materialCount = meshComponent._materialHandles.size();
        for (size_t i = 0; i < materialCount; i++)
        {
            AssetHandle<Material> const& materialHandle = meshComponent._materialHandles[i];
            MaterialId const materialId = meshComponent._materialIds[i];
            materialCache.RemoveMaterial(materialHandle);

            auto const material = materialHandle.Get();
            RemoveTexture(materialCache, textureCache, materialId, material.get(), MaterialTextureSlot::AlbedoMap);
            RemoveTexture(materialCache, textureCache, materialId, material.get(), MaterialTextureSlot::NormalMap);
            RemoveTexture(materialCache, textureCache, materialId, material.get(), MaterialTextureSlot::MetallicMap);
            RemoveTexture(materialCache, textureCache, materialId, material.get(), MaterialTextureSlot::RoughnessMap);
        }

        // Remove material ids from sub-meshes
        auto const mesh = meshComponent._meshHandle.Get();
        auto const& subMeshes = mesh->GetSubmeshes();
        size_t const subMeshCount = subMeshes.size();
        for (size_t i = 0; i < subMeshCount; i++)
        {
            SubMeshId const subMeshId = static_cast<SubMeshId>(i);
            geometryCache.SetSubMeshMaterialId(meshComponent._meshId, subMeshId, Shader::UNUSED_RESOURCE_ID);
        }

        SPDLOG_TRACE("Destroyed MeshComponent");
    }

    void MeshComponent::RegisterTexture(
        MaterialCache& materialCache,
        TextureCache& textureCache,
        MaterialId const& materialId,
        Material const* material,
        MaterialTextureSlot slot
    )
    {
        if (material->HasTexture(slot))
        {
            AssetHandle<Texture> const texture = material->GetTexture(slot);
            SamplerId const samplerId = textureCache.AddSamplerConfig(texture->GetSamplerConfig());
            TextureId const textureId = textureCache.AddTexture(texture);

            materialCache.UpdateMaterialTextureBinding(materialId, slot, samplerId, textureId);
            SPDLOG_TRACE("Associated texture in slot {} with material {} (sampler: {} | texture: {})",
                static_cast<uint32_t>(slot),
                materialId,
                samplerId,
                textureId
            );
        }
    }

    void MeshComponent::RemoveTexture(
        MaterialCache& materialCache,
        TextureCache& textureCache,
        MaterialId const& materialId,
        Material const* material,
        MaterialTextureSlot slot
    )
    {
        if (material->HasTexture(slot))
        {
            AssetHandle<Texture> const texture = material->GetTexture(slot);
            textureCache.RemoveSamplerConfig(texture->GetSamplerConfig());
            textureCache.RemoveTexture(texture);

            materialCache.UpdateMaterialTextureBinding(materialId, slot, Shader::UNUSED_RESOURCE_ID, Shader::UNUSED_RESOURCE_ID);
            SPDLOG_TRACE("Removed texture in slot {} from material {}",
                static_cast<uint32_t>(slot),
                materialId
            );
        }
    }
} // namespace Bonsai

