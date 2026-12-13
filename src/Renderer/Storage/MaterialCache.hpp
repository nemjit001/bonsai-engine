#pragma once
#ifndef BONSAI_MATERIAL_CACHE_HPP
#define BONSAI_MATERIAL_CACHE_HPP

#include <cstdint>
#include <optional>
#include <unordered_map>
#include <vector>
#include <Gfx/BonsaiGraphics.hpp>
#include "Assets/AssetHandle.hpp"
#include "Assets/Material.hpp"
#include "Renderer/ShaderTypes.hpp"
#include "Renderer/UploadPool.hpp"

namespace Bonsai
{
    using MaterialId = uint32_t;
    
    /// @brief Invalid material id, used to mark invalid materials.
    static constexpr MaterialId INVALID_MATERIAL_ID = ~0;

    class MaterialCache
    {
    private:
        explicit MaterialCache(GraphicsDevice* graphicsDevice);

    public:
        /// @brief Create a material cache.
        /// @param graphicsDevice Graphics device to use in the material cache.
        /// @return The material cache.
        static std::optional<MaterialCache> Create(GraphicsDevice* graphicsDevice);

        /// @brief Add a material to the material cache.
        /// @param material Material to add.
        /// @return The assigned material id.
        MaterialId AddMaterial(AssetHandle<Material> const& material);

        /// @brief Remove a material from the material cache.
        /// @param material Material to remove.
        void RemoveMaterial(AssetHandle<Material> const& material);

        /// @brief Update the texture binding for a material id. The texture and sampler ids are returned by the texture cache.
        /// @param materialId Material to update.
        /// @param textureSlot Texture slot to set.
        /// @param samplerId Sampler id to set.
        /// @param textureId Texture id to set.
        void UpdateMaterialTextureBinding(MaterialId const& materialId, MaterialTextureSlot textureSlot, uint32_t samplerId, uint32_t textureId);

        /// @brief Get the host-side material buffer size in bytes.
        /// @return The material buffer size.
        size_t GetMaterialBufferSize() const;

        /// @brief Upload material data using an upload pool.
        /// @param uploadPool Upload pool to use for material data upload.
        /// @param commandBuffer Command buffer to use for transfer commands.
        void UploadMaterialData(UploadPool& uploadPool, GraphicsCommandBuffer* commandBuffer);

        /// @brief Clear the material cache.
        void Clear();

    private:
        /// @brief Allocate the next free material id.
        /// @return The next free material id.
        MaterialId AllocateMaterial();

        /// @brief Free a material id from the cache.
        /// @param materialId Material id to free.
        void FreeMaterial(MaterialId const& materialId);

        /// @brief Reallocate the material buffer if required. This will schedule a copy of old buffer data.
        /// @param commandBuffer Command buffer to use for scheduling buffer copies.
        void ReallocateMaterialBuffer(GraphicsCommandBuffer* commandBuffer);

    private:
        /// @brief Growth factor for device buffers.
        static constexpr size_t BufferGrowthFactor = 2;

        GraphicsDevice* _graphicsDevice = nullptr;

        // -- Material storage -- //
        std::unordered_map<AssetHandle<Material>, MaterialId> _materialCache;
        std::vector<MaterialId> _freeList;

        // -- Host side material storage -- //
        std::vector<uint32_t> _refCounts;
        std::vector<Shader::Material> _materials;
        std::vector<bool> _materialDirtyFlags;

        // -- Device side data -- //
        SizedGraphicsBuffer _materialBuffer;
    };
} // namespace Bonsai

#endif //BONSAI_MATERIAL_CACHE_HPP
