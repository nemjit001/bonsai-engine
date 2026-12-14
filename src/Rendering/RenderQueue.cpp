#include "RenderQueue.hpp"

#include <algorithm>
#include <Core/Logger.hpp>

namespace Bonsai
{
    void RenderQueue::RecordGeometryDraw(RenderQueueType queueType, GeometryDrawCommand const& drawCommand)
    {
        switch (queueType)
        {
        case RenderQueueType::GeometryOpaque: {
            _geometryOpaque.push_back(drawCommand);
        } break;
        default: {
            SPDLOG_WARN("Cannot record geometry draw for render queue {}", (uint32_t)queueType);
        } break;
        }
    }

    void RenderQueue::SortRenderQueue(RenderQueueType queueType)
    {
        // Set up basic predicate based on field order of command sort key
        auto constexpr predicate = [](GeometryDrawCommand const& lhs, GeometryDrawCommand const& rhs) {
            return lhs.sortKey.value < rhs.sortKey.value;
        };

        // Sort requested render queue
        switch (queueType)
        {
        case RenderQueueType::GeometryOpaque: {
            std::sort(_geometryOpaque.begin(), _geometryOpaque.end(), predicate);
        } break;
        }
    }

    void RenderQueue::ClearRenderQueue(RenderQueueType queueType)
    {
        switch (queueType)
        {
        case RenderQueueType::GeometryOpaque:
            _geometryOpaque.clear();
            break;
        default:
            break;
        }
    }

    GeometryDrawCommand const* RenderQueue::GetGeometryDrawCommands(RenderQueueType queueType, size_t& count) const
    {
        switch (queueType)
        {
        case RenderQueueType::GeometryOpaque: {
            count = _geometryOpaque.size();
            return _geometryOpaque.data();
        }
        default: {
            SPDLOG_WARN("Cannot get geometry draw commands for render queue {}", (uint32_t)queueType);
        } break;
        }

        count = 0;
        return nullptr;
    }
} // namespace Bonsai
