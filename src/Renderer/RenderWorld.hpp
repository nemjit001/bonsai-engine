#pragma once
#ifndef BONSAI_RENDER_WORLD_HPP
#define BONSAI_RENDER_WORLD_HPP

#include <cstddef>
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

    /// @brief Sort key for geometry draws in the render queue.
    union GeometryDrawSortKey
    {
        struct Fields
        {
            uint64_t cameraId       : 8;
            uint64_t meshId         : 16;
            uint64_t subMeshId      : 16;
            uint64_t objectId       : 24;
        } fields;
        uint64_t value;
    };
    static_assert(sizeof(GeometryDrawSortKey::Fields) == sizeof(uint64_t), "Size of the GeometryDrawSortKey::Fields is not 64 bits!");
    
    /// @brief Geometry draw command in the render queue.
    struct GeometryDrawCommand
    {
        GeometryDrawSortKey sortKey;
    };

    /// @brief The RenderWorld contains GPU render data.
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

        size_t GetUploadBufferSize() const;

        void UpdateSceneBufferSizes(GraphicsDevice* graphicsDevice, uint32_t framesInFlight);

        void UploadSceneData(GraphicsDevice* graphicsDevice, GraphicsCommandBuffer* commandBuffer, SizedGraphicsBuffer const& uploadBuffer, size_t const& frameOffset) const;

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
