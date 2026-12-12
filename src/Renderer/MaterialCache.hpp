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
        static std::optional<MaterialCache> Create(GraphicsDevice* graphicsDevice);

        MaterialId AddMaterial(AssetHandle<Material> const& material);

        void RemoveMaterial(AssetHandle<Material> const& material);

        size_t GetMaterialBufferSize() const;

        void UploadMaterialData(UploadPool& uploadPool, GraphicsCommandBuffer* commandBuffer);

        void Clear();

    private:
        MaterialId AllocateMaterial();

        void FreeMaterial(MaterialId const& materialId);

        void ReallocateMaterialBuffer(GraphicsCommandBuffer* commandBuffer);

    private:
        /// @brief Growth factor for device buffers.
        static constexpr size_t BufferGrowthFactor = 2;

        GraphicsDevice* _graphicsDevice = nullptr;

        std::unordered_map<AssetHandle<Material>, MaterialId> _materialCache;
        std::vector<MaterialId> _freeList;
        
        std::vector<uint32_t> _refCounts;
        std::vector<Shader::Material> _materials;
        std::vector<bool> _materialDirtyFlags;

        SizedGraphicsBuffer _materialBuffer;
    };
} // namespace Bonsai

#endif //BONSAI_MATERIAL_CACHE_HPP
