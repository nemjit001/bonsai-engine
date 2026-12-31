#pragma once
#ifndef BONSAI_RENDER_MANAGER_HPP
#define BONSAI_RENDER_MANAGER_HPP

#include <Gfx/BonsaiGraphics.hpp>
#include "Application/AppSubsystem.hpp"
#include "Assets/AssetManager.hpp"
#include "Assets/Material.hpp"
#include "Assets/Mesh.hpp"
#include "Assets/Texture.hpp"
#include "Rendering/RenderHandle.hpp"
#include "Rendering/RenderTypes.hpp"

namespace Bonsai
{
    /// @brief Render manager initialization info.
    struct RenderManagerInitializationInfo
    {
        uint32_t framesInFlight = 1u; //< Number of buffered frames to use in the range [0, 3]
    };

    /// @brief The RenderManager provides an abstract rendering interface for Bonsai.
    class RenderManager : public AppSubsystem
    {
    private:
        explicit RenderManager(GraphicsDevice* graphicsDevice);

    public:
        ~RenderManager() override;

        /// @brief Create a RenderManager.
        /// @param initInfo Initialization info for the render manager.
        /// @return The new render manager.
        static std::unique_ptr<RenderManager> Create(RenderManagerInitializationInfo const& initInfo);

        /// @brief Create a render texture.
        /// @param texture Host side texture asset.
        /// @return The render texture handle.
        RenderHandle<RenderTexture> CreateTexture(AssetHandle<Texture> const& texture);

        /// @brief Destroy a render texture.
        /// @param texture Texture to destroy.
        void DestroyTexture(RenderHandle<RenderTexture> const& texture);

        /// @brief Create a render mesh.
        /// @param mesh Host side mesh asset.
        /// @return The render mesh handle.
        RenderHandle<RenderMesh> CreateMesh(AssetHandle<Mesh> const& mesh);

        /// @brief Destroy a render mesh.
        /// @param mesh Mesh to destroy.
        void DestroyMesh(RenderHandle<RenderMesh> const& mesh);

        /// @brief Create a render material.
        /// @param material Host side material asset.
        /// @return The render material handle.
        RenderHandle<RenderMaterial> CreateMaterial(AssetHandle<Material> const& material);

        /// @brief Destroy a render material.
        /// @param material Material to destroy.
        void DestroyMaterial(RenderHandle<RenderMaterial> const& material);

        /// @brief Create a render instance.
        /// @return The render instance handle.
        RenderHandle<RenderInstance> CreateInstance();

        /// @brief Destroy a render instance.
        /// @param instance Instance to destroy.
        void DestroyInstance(RenderHandle<RenderInstance> const& instance);

        /// @brief Begin a new frame using the render manager.
        /// @return `true` on successful frame start.
        bool BeginFrame();

        /// @brief Render a frame using the render manager.
        void RenderFrame();

        /// @brief Wait for the GPU to be idle.
        void WaitForGpuIdle();

    private:
        GraphicsDevice* _graphicsDevice = nullptr;
        FrameContext* _activeFrame = nullptr;
    };
} // namespace Bonsai

#endif //BONSAI_RENDER_MANAGER_HPP
