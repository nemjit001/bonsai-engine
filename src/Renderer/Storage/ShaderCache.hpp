#pragma once
#ifndef BONSAI_SHADER_CACHE_HPP
#define BONSAI_SHADER_CACHE_HPP

#include <optional>
#include <string>
#include <unordered_map>
#include <Gfx/BonsaiGraphics.hpp>

namespace Bonsai
{
    /// @brief A ShaderCache stores related pipeline data by name. It allows for the registration and retrieval of reusable pipeline state.
    class ShaderCache
    {
    private:
        explicit ShaderCache(GraphicsDevice* graphicsDevice);

    public:
        ~ShaderCache() = default;

        ShaderCache(ShaderCache const&) = delete;
        ShaderCache& operator=(ShaderCache const&) = delete;

        ShaderCache(ShaderCache&&) = default;
        ShaderCache& operator=(ShaderCache&&) = default;

        /// @brief Create a shader cache.
        /// @param graphicsDevice Graphics device to use in the shader cache.
        /// @return The shader cache.
        static std::optional<ShaderCache> Create(GraphicsDevice* graphicsDevice);

        /// @brief Insert a descriptor set layout.
        /// @param name Unique identifier for the descriptor set layout.
        /// @param descriptorSetLayoutDesc Description of the descriptor set layout.
        /// @return A boolean indicating success.
        [[nodiscard]] bool InsertDescriptorSetLayout(char const* name, GraphicsDescriptorSetLayoutDesc const& descriptorSetLayoutDesc);

        /// @brief Insert a pipeline layout.
        /// @param name Unique identifier for the pipeline layout.
        /// @param pipelineLayoutDesc Description of the pipeline layout.
        /// @return A boolean indicating success.
        [[nodiscard]] bool InsertPipelineLayout(char const* name, GraphicsPipelineLayoutDesc const& pipelineLayoutDesc);

        /// @brief Insert a render pipeline.
        /// @param name Unique identifier for the pipeline.
        /// @param pipelineDesc Description of the pipeline.
        /// @return A boolean indicating success.
        [[nodiscard]] bool InsertRenderPipeline(char const* name, GraphicsRenderPipelineDesc const& pipelineDesc);
        
        /// @brief Insert a compute pipeline.
        /// @param name Unique identifier for the pipeline.
        /// @param pipelineDesc Description of the pipeline.
        /// @return A boolean indicating success.
        [[nodiscard]] bool InsertComputePipeline(char const* name, GraphicsComputePipelineDesc const& pipelineDesc);

        /// @brief Get a descriptor set layout by name.
        /// @param name Name used to register the descriptor set layout.
        /// @return The descriptor set layout graphics handle.
        GraphicsHandle<GraphicsDescriptorSetLayout> GetDescriptorSetLayout(char const* name) const;

        /// @brief Get a pipeline layout by name.
        /// @param name Name used to register the pipeline layout.
        /// @return The pipeline layout graphics handle.
        GraphicsHandle<GraphicsPipelineLayout> GetPipelineLayout(char const* name) const;

        /// @brief Get a render pipeline by name.
        /// @param name Name used to register the render pipeline.
        /// @return The render pipeline graphics handle.
        GraphicsHandle<GraphicsRenderPipeline> GetRenderPipeline(char const* name) const;

        /// @brief Get a compute pipeline by name.
        /// @param name Name used to register the compute pipeline.
        /// @return The compute pipeline graphics handle.
        GraphicsHandle<GraphicsComputePipeline> GetComputePipeline(char const* name) const;

        /// @brief Clear the shader cache.
        void Clear();

    private:
        GraphicsDevice* _graphicsDevice = nullptr;
        std::unordered_map<std::string, GraphicsHandle<GraphicsDescriptorSetLayout>> _descriptorSetLayouts;
        std::unordered_map<std::string, GraphicsHandle<GraphicsPipelineLayout>> _pipelineLayouts;
        std::unordered_map<std::string, GraphicsHandle<GraphicsRenderPipeline>> _renderPipelines;
        std::unordered_map<std::string, GraphicsHandle<GraphicsComputePipeline>> _computePipelines;
    };
} // namespace Bonsai

#endif //BONSAI_SHADER_CACHE_HPP
