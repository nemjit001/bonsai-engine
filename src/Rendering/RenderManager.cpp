#include "RenderManager.hpp"

namespace Bonsai
{
    bool RenderManager::Initialize(RenderManagerInitInfo const& initInfo)
    {
        return true;
    }

    void RenderManager::Shutdown()
    {
        //
    }

    MeshId RenderManager::AddMesh(AssetHandle<Mesh> const& mesh)
    {
        return INVALID_RENDER_ID;
    }

    TextureId RenderManager::AddTexture(AssetHandle<Texture> const& texture)
    {
        return INVALID_RENDER_ID;
    }

    MaterialId RenderManager::AddMaterial(AssetHandle<Material> const& material)
    {
        return INVALID_RENDER_ID;
    }

    CameraId RenderManager::AddCamera(entt::entity const& entity)
    {
        return INVALID_RENDER_ID;
    }

    RenderObjectId RenderManager::AddRenderObject(entt::entity const& entity)
    {
        return INVALID_RENDER_ID;
    }

    void RenderManager::RemoveMesh(MeshId const& meshId)
    {
        //
    }

    void RenderManager::RemoveTexture(TextureId const& textureId)
    {
        //
    }

    void RenderManager::RemoveMaterial(MaterialId const& materialId)
    {
        //
    }

    void RenderManager::RemoveCamera(CameraId const& cameraId)
    {
        //
    }

    void RenderManager::RemoveRenderObject(RenderObjectId const& renderObjectId)
    {
        //
    }

    void RenderManager::SetMaterialData(MaterialId const& materialId, RenderMaterial const& material)
    {
        //
    }

    void RenderManager::SetCameraData(CameraId const& cameraId, RenderCamera const& camera)
    {
        //
    }

    void RenderManager::SetRenderObjectData(RenderObjectId const& renderObjectId, RenderObject const& renderObject)
    {
        //
    }

    bool RenderManager::StartFrame()
    {
        return true;
    }

    void RenderManager::RenderFrame()
    {
        //
    }

    void RenderManager::AddGeometryDraw(RenderPassType passType, CameraId const& cameraId, RenderObjectId const& renderObjectId, MeshId const& meshId, MaterialId const& materialId)
    {
        //
    }
} // namespace Bonsai
