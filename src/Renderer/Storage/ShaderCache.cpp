#include "ShaderCache.hpp"

namespace Bonsai
{
    ShaderCache::ShaderCache(GraphicsDevice* graphicsDevice)
        :
        _graphicsDevice(graphicsDevice)
    {
        //
    }

    std::optional<ShaderCache> ShaderCache::Create(GraphicsDevice* graphicsDevice)
    {
        if (graphicsDevice == nullptr) {
            return {};
        }

        return ShaderCache(graphicsDevice);
    }

    bool ShaderCache::InsertDescriptorSetLayout(char const* name, GraphicsDescriptorSetLayoutDesc const& descriptorSetLayoutDesc)
    {
        GraphicsHandle<GraphicsDescriptorSetLayout> descriptorSetLayout = _graphicsDevice->CreateDescriptorSetLayout(descriptorSetLayoutDesc);
        if (!descriptorSetLayout) {
            return false;
        }

        auto const result = _descriptorSetLayouts.insert_or_assign(std::string(name), descriptorSetLayout);
        return result.second;
    }

    bool ShaderCache::InsertPipelineLayout(char const* name, GraphicsPipelineLayoutDesc const& pipelineLayoutDesc)
    {
        GraphicsHandle<GraphicsPipelineLayout> pipelineLayout = _graphicsDevice->CreatePipelineLayout(pipelineLayoutDesc);
        if (!pipelineLayout) {
            return false;
        }

        auto const result = _pipelineLayouts.insert_or_assign(std::string(name), pipelineLayout);
        return result.second;
    }

    bool ShaderCache::InsertRenderPipeline(char const* name, GraphicsRenderPipelineDesc const& pipelineDesc)
    {
        GraphicsHandle<GraphicsRenderPipeline> renderPipeline = _graphicsDevice->CreateRenderPipeline(pipelineDesc);
        if (!renderPipeline) {
            return false;
        }

        auto const result = _renderPipelines.insert_or_assign(std::string(name), renderPipeline);
        return result.second;
    }
    
    bool ShaderCache::InsertComputePipeline(char const* name, GraphicsComputePipelineDesc const& pipelineDesc)
    {
        GraphicsHandle<GraphicsComputePipeline> computePipeline = _graphicsDevice->CreateComputePipeline(pipelineDesc);
        if (!computePipeline) {
            return false;
        }

        auto const result = _computePipelines.insert_or_assign(std::string(name), computePipeline);
        return result.second;
    }

    GraphicsHandle<GraphicsDescriptorSetLayout> ShaderCache::GetDescriptorSetLayout(char const* name) const
    {
        auto const iter = _descriptorSetLayouts.find(name);
        if (iter == _descriptorSetLayouts.end()) {
            return {};
        }

        return iter->second;
    }

    GraphicsHandle<GraphicsPipelineLayout> ShaderCache::GetPipelineLayout(char const* name) const
    {
        auto const iter = _pipelineLayouts.find(name);
        if (iter == _pipelineLayouts.end()) {
            return {};
        }

        return iter->second;
    }

    GraphicsHandle<GraphicsRenderPipeline> ShaderCache::GetRenderPipeline(char const* name) const
    {
        auto const iter = _renderPipelines.find(name);
        if (iter == _renderPipelines.end()) {
            return {};
        }

        return iter->second;
    }

    GraphicsHandle<GraphicsComputePipeline> ShaderCache::GetComputePipeline(char const* name) const
    {
        auto const iter = _computePipelines.find(name);
        if (iter == _computePipelines.end()) {
            return {};
        }

        return iter->second;
    }

    void ShaderCache::Clear()
    {
        _descriptorSetLayouts.clear();
        _pipelineLayouts.clear();
        _renderPipelines.clear();
        _computePipelines.clear();
    }
} // namespace Bonsai
