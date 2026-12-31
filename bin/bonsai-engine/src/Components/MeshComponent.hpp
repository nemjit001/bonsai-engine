#pragma once
#ifndef BONSAI_MESH_COMPONENT
#define BONSAI_MESH_COMPONENT

#include <entt/entt.hpp>
#include "Assets/AssetManager.hpp"
#include "Assets/Mesh.hpp"
#include "Rendering/RenderHandle.hpp"
#include "Rendering/RenderTypes.hpp"
#include "Components/RenderComponent.hpp"

namespace Bonsai
{
    /// @brief The MeshComponent stores an asset handle to a mesh.
    class MeshComponent : public RenderComponent
    {
    public:
        explicit MeshComponent(AssetHandle<Mesh> const& mesh)
            : _mesh(mesh) {}

        static void on_construct(entt::registry& registry, entt::entity const& entity);
        static void on_destroy(entt::registry& registry, entt::entity const& entity);

        /// @brief Get the stored mesh handle.
        /// @return The stored mesh handle.
        AssetHandle<Mesh> const& GetMesh() const { return _mesh; };

        /// @brief Set the stored mesh handle.
        /// @param mesh The new mesh handle.
        void SetMesh(AssetHandle<Mesh> const& mesh);

    protected:
        void RegisterRenderData() override final;
        void RemoveRenderData() override final;

    private:
        AssetHandle<Mesh> _mesh;
        RenderHandle<RenderMesh> _renderMesh;
    };
} // namespace Bonsai

#endif //BONSAI_MESH_COMPONENT
