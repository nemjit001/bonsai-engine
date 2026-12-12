#pragma once
#ifndef BONSAI_RENDER_WORLD_HPP
#define BONSAI_RENDER_WORLD_HPP

#include <cstdint>
#include <optional>
#include <unordered_map>
#include <vector>
#include <entt/entt.hpp>
#include <Gfx/BonsaiGraphics.hpp>
#include "Renderer/ShaderTypes.hpp"
#include "Renderer/UploadPool.hpp"

namespace Bonsai
{
    using CameraId = uint32_t;
    using RenderObjectId = uint32_t;
    
    /// @brief Invalid camera id, used to mark invalid cameras.
    static constexpr CameraId INVALID_CAMERA_ID = ~0;
    /// @brief Invalid render object id, used to mark invalid render objects
    static constexpr RenderObjectId INVALID_RENDER_OBJECT_ID = ~0;

    /// @brief The RenderWorld contains a GPU-friendly representation of scene entities.
    class RenderWorld
    {
    private:
        RenderWorld(GraphicsDevice* graphicsDevice, uint32_t framesInFlight);

    public:
        /// @brief Create a render world.
        /// @param graphicsDevice Graphics device to use in the render world.
        /// @param framesInFlight Number of frames in flight, accounts for buffering of dynamic data.
        /// @return The render world.
        static std::optional<RenderWorld> Create(GraphicsDevice* graphicsDevice, uint32_t framesInFlight);

        /// @brief Add a camera entity to the render world.
        /// @param entity Entity to add.
        /// @return The assigned camera id.
        CameraId AddCamera(entt::entity const& entity);

        /// @brief Add a render object entity to the render world.
        /// @param entity Entity to add.
        /// @return The assigned render object id.
        RenderObjectId AddRenderObject(entt::entity const& entity);

        /// @brief Remove a camera entity from the render world.
        /// @param entity Entity to remove.
        void RemoveCamera(entt::entity const& entity);

        /// @brief Remove a render object entity from the render world.
        /// @param entity Entity to remove.
        void RemoveRenderObject(entt::entity const& entity);

        /// @brief Check if a camera entity exists in the render world.
        /// @param entity Entity to check.
        /// @return `true` if the entity is a camera entity in the render world.
        bool HasCamera(entt::entity const& entity) const;

        /// @brief Check if a render object entity exists in the render world.
        /// @param entity Entity to check.
        /// @return `true` if the entity is a render object entity in the render world.
        bool HasRenderObject(entt::entity const& entity) const;

        /// @brief Get the camera id for an entity.
        /// @param entity Entity to query.
        /// @return The camera id.
        CameraId GetCameraId(entt::entity const& entity) const;

        /// @brief Get the render object id for an entity.
        /// @param entity Entity to query.
        /// @return The render object id.
        RenderObjectId GetRenderObjectId(entt::entity const& entity) const;

        /// @brief Set the camera data for an entity in the render world.
        /// @param entity Entity to update.
        /// @param data Camera data to set.
        void SetCameraData(entt::entity const& entity, Shader::Camera const& data);

        /// @brief Set the render object data for an entity in the render world.
        /// @param entity Entity to update.
        /// @param data Render object data to set.
        void SetRenderObjectData(entt::entity const& entity, Shader::RenderObject const& data);

        /// @brief Get the size of the host-side camera buffer in bytes. This is the size NOT adjusted for frame buffering.
        /// @return The camera buffer size.
        size_t GetCameraBufferSize() const;

        /// @brief Get the size of the host-side render object buffer in bytes. This is the size NOT adjusted for frame buffering.
        /// @return The render object buffer size.
        size_t GetRenderObjectBufferSize() const;

        /// @brief Get the camera buffer.
        /// @return The camera buffer.
        GraphicsHandle<GraphicsBuffer> GetCameraBuffer() const { return _cameraBuffer.buffer; }

        /// @brief Get the render object buffer.
        /// @return The render object buffer.
        GraphicsHandle<GraphicsBuffer> GetRenderObjectBuffer() const { return _renderObjectBuffer.buffer; }

        /// @brief Upload the scene data using an upload pool.
        /// @param uploadPool Upload pool to use for scene data upload.
        /// @param commandBuffer Command buffer to use for transfer commands.
        /// @param frameOffset Current frame offset in range [0, framesInFligh].
        void UploadSceneData(UploadPool& uploadPool, GraphicsCommandBuffer* commandBuffer, size_t frameOffset);

        /// @brief Clear the render world data.
        void Clear();

    private:
        GraphicsDevice* _graphicsDevice = nullptr;
        uint32_t _framesInFlight = 0;

        //-- Entity storage --//
        CameraId _maxCameraId = 0;
        std::unordered_map<entt::entity, CameraId> _entityToCamera;
        std::vector<CameraId> _cameraFreeList;

        RenderObjectId _maxRenderObjectId = 0;
        std::unordered_map<entt::entity, RenderObjectId> _entityToRenderObject;
        std::vector<RenderObjectId> _renderObjectFreeList;

        //-- Host side data buffers --//
        std::vector<Shader::Camera> _cameras;
        std::vector<Shader::RenderObject> _renderObjects;

        //-- Device side data buffers --//
        SizedGraphicsBuffer _cameraBuffer;
        SizedGraphicsBuffer _renderObjectBuffer;
    };
} // namespace Bonsai

#endif //BONSAI_RENDER_WORLD_HPP
