#pragma once
#ifndef BONSAI_RENDER_MANAGER_HPP
#define BONSAI_RENDER_MANAGER_HPP

#include <cstdint>
#include <entt/entt.hpp>
#include "Assets/AssetManager.hpp"
#include "Assets/Material.hpp"
#include "Assets/Mesh.hpp"
#include "Assets/Texture.hpp"
#include "Rendering/RenderTypes.hpp"

namespace Bonsai
{
    /// @brief Enumeration of high level render passes.
    enum class RenderPassType : uint8_t
    {
        ShadowMapping       = 0,
        OpaqueGeometry      = 1,
        TransparentGeometry = 2,
    };

    /// @brief Initialization info for the render manager.
    struct RenderManagerInitInfo
    {
        uint32_t framesInFlight;
    };

    /// @brief The RenderManager exposes a high level render interface for other systems.
    class RenderManager
    {
    public:
        /// @brief Initialize the render manager.
        /// @param initInfo Initialization info.
        /// @return `true` on successful initialization.
        bool Initialize(RenderManagerInitInfo const& initInfo);

        /// @brief Shut down the render manager.
        void Shutdown();

        /// @brief Add a mesh to the renderer.
        /// @param mesh Mesh asset to add.
        /// @return The assigned mesh id.
        [[nodiscard]] MeshId AddMesh(AssetHandle<Mesh> const& mesh);

        /// @brief Add a texture to the renderer.
        /// @param texture Texture asset to add.
        /// @return The assigned texture id.
        [[nodiscard]] TextureId AddTexture(AssetHandle<Texture> const& texture);

        /// @brief Add a material to the renderer.
        /// @param material Material asset to add.
        /// @return The assigned material id.
        [[nodiscard]] MaterialId AddMaterial(AssetHandle<Material> const& material);

        /// @brief Add a camera to the renderer.
        /// @param entity Entity to mark as camera.
        /// @return The assigned camera id.
        [[nodiscard]] CameraId AddCamera(entt::entity const& entity);

        /// @brief Add a render object to the renderer.
        /// @param entity Entity to mark as render object.
        /// @return The assigned render object id.
        [[nodiscard]] RenderObjectId AddRenderObject(entt::entity const& entity);

        /// @brief Remove a mesh from the renderer.
        /// @param meshId Mesh id to remove.
        void RemoveMesh(MeshId const& meshId);

        /// @brief Remove a texture from the renderer.
        /// @param textureId Texture id to remove.
        void RemoveTexture(TextureId const& textureId);

        /// @brief Remove a material from the renderer.
        /// @param materialId Material id to remove.
        void RemoveMaterial(MaterialId const& materialId);

        /// @brief Remove a camera from the renderer.
        /// @param cameraId Camera id to remove.
        void RemoveCamera(CameraId const& cameraId);

        /// @brief Remove a render object from the renderer.
        /// @param renderObjectId Render object id to remove.
        void RemoveRenderObject(RenderObjectId const& renderObjectId);

        /// @brief Set the render material data for a material.
        /// @param materialId Material id to set data for.
        /// @param material Material data.
        void SetMaterialData(MaterialId const& materialId, RenderMaterial const& material);

        /// @brief Set the render camera data for a camera.
        /// @param cameraId Camera id to set data for.
        /// @param camera Camera data.
        void SetCameraData(CameraId const& cameraId, RenderCamera const& camera);

        /// @brief Set the render object data for a render object.
        /// @param renderObjectId Render object id to set data for.
        /// @param renderObject Render object data.
        void SetRenderObjectData(RenderObjectId const& renderObjectId, RenderObject const& renderObject);

        /// @brief Start a render frame.
        /// @return `true` on successful frame start.
        [[nodiscard]] bool StartFrame();

        /// @brief Render a frame.
        void RenderFrame();

        /// @brief Add a geometry draw to the current frame.
        /// @param passType Render pass type to record geometry draw for.
        /// @param cameraId Camera id to record draw for.
        /// @param renderObjectId Render object id to draw.
        /// @param meshId Mesh id to draw.
        /// @param materialId Material id to draw.
        void AddGeometryDraw(RenderPassType passType, CameraId const& cameraId, RenderObjectId const& renderObjectId, MeshId const& meshId, MaterialId const& materialId);
    };
} // namespace Bonsai

#endif //BONSAI_RENDER_MANAGER_HPP
