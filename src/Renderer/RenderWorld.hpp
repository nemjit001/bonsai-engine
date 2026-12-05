#pragma once
#ifndef BONSAI_RENDER_WORLD_HPP
#define BONSAI_RENDER_WORLD_HPP

#include <cstdint>
#include <unordered_map>
#include <vector>
#include <entt/entt.hpp>
#include <Gfx/BonsaiGraphics.hpp>
#include "Renderer/ShaderTypes.hpp"

namespace Bonsai
{
    using CameraId = uint32_t;
    using RenderObjectId = uint32_t;

    /// @brief The RenderWorld contains a GPU-friendly representation of scene entities.
    class RenderWorld
    {
    public:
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

        /// @brief Set the camera data for an entity in the render world.
        /// @param entity Entity to update.
        /// @param data Camera data to set.
        void SetCameraData(entt::entity const& entity, Shader::Camera const& data);

        /// @brief Set the render object data for an entity in the render world.
        /// @param entity Entity to update.
        /// @param data Render object data to set.
        void SetRenderObjectData(entt::entity const& entity, Shader::RenderObject const& data);

        /// @brief Get the host side camera data.
        /// @return The host side camera data pointer.
        Shader::Camera const* GetCameraData() const { return _cameras.data(); }

        /// @brief Get the host side render object data.
        /// @return The host side render object data pointer.
        Shader::RenderObject const* GetRenderObjectData() const { return _renderObjects.data(); }

        /// @brief Get the required upload buffer size.
        /// @return The required upload buffer size for a worst-case upload.
        size_t GetUploadBufferSize() const;

        /// @brief Get the size of the camera buffer in bytes. This is the size NOT adjusted for frame buffering.
        /// @return The camera buffer size.
        size_t GetCameraBufferSize() const;

        /// @brief Get the size of the render object buffer in bytes. This is the size NOT adjusted for frame buffering.
        /// @return The render object buffer size.
        size_t GetRenderObjectBufferSize() const;

        /// @brief Get the camera buffer.
        /// @return The camera buffer.
        GraphicsHandle<GraphicsBuffer> GetCameraBuffer() const { return _cameraBuffer.buffer; }

        /// @brief Get the render object buffer.
        /// @return The render object buffer.
        GraphicsHandle<GraphicsBuffer> GetRenderObjectBuffer() const { return _renderObjectBuffer.buffer; }

        /// @brief Update the scene buffer sizes, possible reallocating scene buffers.
        /// @param graphicsDevice Graphics device to use for buffer creation.
        /// @param framesInFlight Number of frames in flight, used for buffering.
        void UpdateSceneBufferSizes(GraphicsDevice* graphicsDevice, uint32_t framesInFlight);

        /// @brief Clear the render world data.
        void Clear();

    private:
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
