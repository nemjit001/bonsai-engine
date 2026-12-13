#pragma once
#ifndef BONSAI_RENDER_QUEUE_HPP
#define BONSAI_RENDER_QUEUE_HPP

#include <cstdint>
#include <vector>
#include "Storage/GeometryCache.hpp"

namespace Bonsai
{
    /// @brief Enumeration of render queue types.
    enum class RenderQueueType : uint32_t
    {
        GeometryOpaque = 0,
    };

    /// @brief Sort key for geometry draws. Allows sorting of draw commands by access frequency of data.
    union GeometryDrawSortKey
    {
        struct Fields
        {
            uint64_t cameraId       : 8;
            uint64_t meshId         : 16;
            uint64_t materialId     : 10;
            uint64_t subMeshId      : 10;
            uint64_t renderObjectId : 20;
        } fields;
        uint64_t value;
    };
    static_assert(sizeof(GeometryDrawSortKey::Fields) == sizeof(uint64_t), "Size of GeometryDrawSortKey fields is not 64 bits!");

    /// @brief The GeometryDrawCommand stores draw data and allows sorting of draws by the sort key.
    struct GeometryDrawCommand
    {
        GeometryDrawSortKey sortKey;
        RenderMesh renderMesh;
        SubMeshDrawRange subMeshDrawRange;
    };

    /// @brief The RenderQueue manages draw lists for different render passes.
    class RenderQueue
    {
    public:
        /// @brief Record a geometry draw for a render queue type.
        /// @param queueType Queue type to record geometry draw for.
        /// @param drawCommand Draw command to record.
        void RecordGeometryDraw(RenderQueueType queueType, GeometryDrawCommand const& drawCommand);

        /// @brief Sort a render queue type.
        /// @param queueType Render queue type to sort.
        void SortRenderQueue(RenderQueueType queueType);

        /// @brief Clear a render queue type of stale draw commands.
        /// @param queueType Render queue type to clear.
        void ClearRenderQueue(RenderQueueType queueType);

        /// @brief Get the geometry draw commands for a render queue type.
        /// @param queueType Render queue type to get geometry draw commands for.
        /// @param count Out number of stored draw commands for render queue type.
        /// @return A pointer to the array of geometry draw commands.
        GeometryDrawCommand const* GetGeometryDrawCommands(RenderQueueType queueType, size_t& count) const;

    private:
        std::vector<GeometryDrawCommand> _geometryOpaque;
    };
} // namespace Bonsai

#endif //BONSAI_RENDER_QUEUE_HPP
