#pragma once
#ifndef BONSAI_MATERIAL_COMPONENT_HPP
#define BONSAI_MATERIAL_COMPONENT_HPP

#include <entt/entt.hpp>
#include "Assets/AssetManager.hpp"
#include "Assets/Material.hpp"
#include "Rendering/RenderHandle.hpp"
#include "Rendering/RenderTypes.hpp"
#include "Components/RenderComponent.hpp"

namespace Bonsai
{
    /// @brief The MaterialComponent stores an asset handle to a material.
    class MaterialComponent : public RenderComponent
    {
    public:
        explicit MaterialComponent(AssetHandle<Material> const& material)
            : _material(material) {}

        static void on_construct(entt::registry& registry, entt::entity const& entity);
        static void on_destroy(entt::registry& registry, entt::entity const& entity);

        /// @brief Get the stored material handle.
        /// @return The stored material handle.
        AssetHandle<Material> const& GetMaterial() const { return _material; };

        /// @brief Set the stored material handle.
        /// @param material The new material handle.
        void SetMaterial(AssetHandle<Material> const& material);

    private:
        void RegisterRenderData() override final;
        void RemoveRenderData() override final;

    private:
        AssetHandle<Material> _material;
        RenderHandle<RenderMaterial> _renderMaterial;
    };
} // namespace Bonsai

#endif //BONSAI_MATERIAL_COMPONENT_HPP
