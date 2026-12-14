#include "MaterialCache.hpp"

#include <Core/Logger.hpp>
#include "Rendering/Renderer/UploadPool.hpp"

namespace Bonsai
{
    MaterialCache::MaterialCache(GraphicsDevice* graphicsDevice)
        :
        _graphicsDevice(graphicsDevice)
    {
        //
    }

    std::optional<MaterialCache> MaterialCache::Create(GraphicsDevice* graphicsDevice)
    {
        if (graphicsDevice == nullptr) {
            return {};
        }

        return MaterialCache(graphicsDevice);
    }

    MaterialId MaterialCache::AddMaterial(AssetHandle<Material> const& material)
    {
        // Determine if material already exists
        auto const iter = _materialCache.find(material);
        if (iter != _materialCache.end())
        {
            MaterialId const materialId = iter->second;
            _refCounts[materialId] += 1;
            return materialId;
        }

        // Get material asset
        auto const materialAsset = material.Get();

        // Allocate material
        MaterialId const materialId = AllocateMaterial();
        Shader::Material& materialData = _materials[materialId];
        materialData.albedo = materialAsset->GetAlbedoValue();
        materialData.metallic = materialAsset->GetMetallicValue();
        materialData.roughness = materialAsset->GetRoughnessValue();
        for (auto& textureBindings : materialData.textures) {
            textureBindings = Shader::TextureBinding{ Shader::UNUSED_RESOURCE_ID, Shader::UNUSED_RESOURCE_ID };
        }

        _materialCache.insert({ material, materialId });
        return materialId;
    }

    void MaterialCache::RemoveMaterial(AssetHandle<Material> const& material)
    {
        auto const iter = _materialCache.find(material);
        if (iter == _materialCache.end()) {
            return;
        }

        MaterialId const materialId = iter->second;
        if (_refCounts[materialId] == 0)
        {
            SPDLOG_WARN("Attempting to free material {} with refcount of 0!", materialId);
            return;
        }

        _refCounts[materialId] -= 1;
        if (_refCounts[materialId] == 0)
        {
            FreeMaterial(materialId);
            _materialCache.erase(iter);
        }
    }

    void MaterialCache::UpdateMaterialTextureBinding(MaterialId const& materialId, MaterialTextureSlot textureSlot, uint32_t samplerId, uint32_t textureId)
    {
        if (materialId >= _materials.size()) {
            return;
        }

        // Validate slot bounds
        size_t const slotIndex = static_cast<size_t>(textureSlot);
        if (slotIndex >= Shader::MATERIAL_TEXTURE_SLOT_COUNT) {
            return;
        }

        // Update material
        Shader::Material& material = _materials[materialId];
        material.textures[slotIndex] = Shader::TextureBinding{ samplerId, textureId };
        _materialDirtyFlags[materialId] = true;
    }

    size_t MaterialCache::GetMaterialBufferSize() const
    {
        return sizeof(Shader::Material) * _materials.size();
    }

    void MaterialCache::UploadMaterialData(UploadPool& uploadPool, GraphicsCommandBuffer* commandBuffer)
    {
        // Reallocate buffer
        ReallocateMaterialBuffer(commandBuffer);

        // Upload materials
        size_t const materialCount = _materials.size();
        for (size_t i = 0; i < materialCount; i++)
        {
            // Skip non-dirty materials
            if (!_materialDirtyFlags[i]) {
                continue;
            }

            // Upload material data
            // TODO(nemjit001): amortize copy regions by copying adjacent dirty regions in 1 command
            Shader::Material const& materialData = _materials[i];
            size_t const materialDataOffset = sizeof(Shader::Material) * i;
            if (!uploadPool.UploadToBuffer(commandBuffer, _materialBuffer.buffer.Get(), &materialData, sizeof(Shader::Material), materialDataOffset))
            {
                SPDLOG_WARN("Could not upload material data for material {} this frame!", i);
                break;
            }

            // Mark material as no longer dirty
            _materialDirtyFlags[i] = false;
        }
    }

    void MaterialCache::Clear()
    {
        _materialCache.clear();
        _freeList.clear();
        _refCounts.clear();
        _materials.clear();
        _materialDirtyFlags.clear();
    }

    MaterialId MaterialCache::AllocateMaterial()
    {
        if (!_freeList.empty())
        {
            MaterialId const materialId = _freeList.back();
            _freeList.pop_back();
            _refCounts[materialId] = 1;
            _materialDirtyFlags[materialId] = true;
            return materialId;
        }

        MaterialId const materialId = static_cast<MaterialId>(_materials.size());
        _refCounts.emplace_back(1);
        _materials.emplace_back();
        _materialDirtyFlags.emplace_back(true);
        return materialId;
    }

    void MaterialCache::FreeMaterial(MaterialId const& materialId)
    {
        if (materialId >= _materials.size()) {
            return;
        }

        // Clear material data
        _materials[materialId] = Shader::Material{};
        _freeList.push_back(materialId);
    }

    void MaterialCache::ReallocateMaterialBuffer(GraphicsCommandBuffer* commandBuffer)
    {
        size_t const requiredMaterialBufferSize = GetMaterialBufferSize();
        if (requiredMaterialBufferSize > _materialBuffer.size || _materialBuffer.buffer == nullptr)
        {
            size_t const targetSize = std::max(requiredMaterialBufferSize, BufferGrowthFactor * _materialBuffer.size);
            GraphicsBufferDesc materialBufferDesc{};
            materialBufferDesc.heapType = GraphicsHeapType_Default;
            materialBufferDesc.size = std::max(targetSize, sizeof(Shader::Material)); // Avoid zero sized buffers by allocating at least 1 entry
            materialBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferSrc | GraphicsBufferUsage_TransferDst;

            // Create buffer and copy over old data
            GraphicsHandle<GraphicsBuffer> newMaterialBuffer = _graphicsDevice->CreateBuffer(materialBufferDesc);
            if (_materialBuffer.buffer != nullptr) {
                commandBuffer->CopyBufferToBuffer(_materialBuffer.buffer.Get(), newMaterialBuffer.Get(), _materialBuffer.size, 0, 0);
            }

            // Set new buffer data
            _materialBuffer.buffer = newMaterialBuffer;
            _materialBuffer.size = materialBufferDesc.size;
        }
    }
} // namespace Bonsai
