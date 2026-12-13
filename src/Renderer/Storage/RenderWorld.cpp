#include "RenderWorld.hpp"

#include <Core/Logger.hpp>

namespace Bonsai
{
    RenderWorld::RenderWorld(GraphicsDevice* graphicsDevice, uint32_t framesInFlight)
        :
        _graphicsDevice(graphicsDevice),
        _framesInFlight(framesInFlight)
    {
        //
    }

    std::optional<RenderWorld> RenderWorld::Create(GraphicsDevice* graphicsDevice, uint32_t framesInFlight)
    {
        if (graphicsDevice == nullptr) {
            return {};
        }

        return RenderWorld(graphicsDevice, framesInFlight);
    }

    CameraId RenderWorld::AddCamera(entt::entity const& entity)
    {
        if (!_cameraFreeList.empty())
        {
            CameraId const cameraId = _cameraFreeList.back();
            _cameraFreeList.pop_back();
            _entityToCamera.insert({ entity, cameraId });
            return cameraId;
        }

        CameraId const cameraId = static_cast<CameraId>(_cameras.size());
        _cameras.emplace_back();

        _entityToCamera.insert({ entity, cameraId });
        return cameraId;
    }

    RenderObjectId RenderWorld::AddRenderObject(entt::entity const& entity)
    {
        if (!_renderObjectFreeList.empty())
        {
            RenderObjectId const renderObjectId = _renderObjectFreeList.back();
            _renderObjectFreeList.pop_back();
            _entityToCamera.insert({ entity, renderObjectId });
            return renderObjectId;
        }

        RenderObjectId const renderObjectId = static_cast<RenderObjectId>(_renderObjects.size());
        _renderObjects.emplace_back();

        _entityToRenderObject.insert({ entity, renderObjectId });
        return renderObjectId;
    }

    void RenderWorld::RemoveCamera(entt::entity const& entity)
    {
        auto const iter = _entityToCamera.find(entity);
        if (iter == _entityToCamera.end()) {
            return;
        }

        _cameraFreeList.push_back(iter->second);
        _entityToCamera.erase(iter);
    }

    void RenderWorld::RemoveRenderObject(entt::entity const& entity)
    {
        auto const iter = _entityToRenderObject.find(entity);
        if (iter == _entityToRenderObject.end()) {
            return;
        }

        _renderObjectFreeList.push_back(iter->second);
        _entityToRenderObject.erase(iter);
    }
    
    bool RenderWorld::HasCamera(entt::entity const& entity) const
    {
        return _entityToCamera.find(entity) != _entityToCamera.end();
    }
    
    bool RenderWorld::HasRenderObject(entt::entity const& entity) const
    {
        return _entityToRenderObject.find(entity) != _entityToRenderObject.end();
    }

    void RenderWorld::SetCameraData(CameraId const& cameraId, Shader::Camera const& data)
    {
        if (cameraId >= _cameras.size()) {
            return;
        }

        _cameras[cameraId] = data;
    }
        
    void RenderWorld::SetRenderObjectData(RenderObjectId const& renderObjectId, Shader::RenderObject const& data)
    {
        if (renderObjectId >= _renderObjects.size()) {
            return;
        }

        _renderObjects[renderObjectId] = data;
    }

    size_t RenderWorld::GetCameraBufferSize() const
    {
        return sizeof(Shader::Camera) * _cameras.size();
    }

    size_t RenderWorld::GetRenderObjectBufferSize() const
    {
        return sizeof(Shader::RenderObject) * _renderObjects.size();
    }

    void RenderWorld::UploadSceneData(UploadPool& uploadPool, GraphicsCommandBuffer* commandBuffer, FrameId frameOffset)
    {
        // Reallocate scene buffers
        ReallocateBuffers(commandBuffer);

        // Upload scene data
        size_t const cameraBufferSize = GetCameraBufferSize();
        size_t const cameraBufferOffset = cameraBufferSize * frameOffset;
        if (!uploadPool.UploadToBuffer(commandBuffer, _cameraBuffer.buffer.Get(), _cameras.data(), cameraBufferSize, cameraBufferOffset))
        {
            SPDLOG_WARN("Could not upload camera data this frame!");
            return;
        }

        size_t const renderObjectBufferSize = GetRenderObjectBufferSize();
        size_t const renderObjectBufferOffset = renderObjectBufferSize * frameOffset;
        if (!uploadPool.UploadToBuffer(commandBuffer, _renderObjectBuffer.buffer.Get(), _renderObjects.data(), renderObjectBufferSize, renderObjectBufferOffset))
        {
            SPDLOG_WARN("Could not upload render object data this frame!");
            return;
        }
    }

    void RenderWorld::Clear()
    {
        // Clear entity mappings
        _entityToCamera.clear();
        _entityToRenderObject.clear();

        // Clear host side data
        _cameras.clear();
        _renderObjects.clear();

        // Release device side data
        _cameraBuffer.buffer.Reset();
        _renderObjectBuffer.buffer.Reset();
    }

    void RenderWorld::ReallocateBuffers(GraphicsCommandBuffer* commandBuffer)
    {
        size_t const requiredCameraBufferSize = GetCameraBufferSize() * _framesInFlight;
        if (requiredCameraBufferSize > _cameraBuffer.size || _cameraBuffer.buffer == nullptr)
        {
            size_t const targetSize = std::max(requiredCameraBufferSize, BufferGrowthFactor * _cameraBuffer.size);
            GraphicsBufferDesc cameraBufferDesc{};
            cameraBufferDesc.heapType = GraphicsHeapType_Default;
            cameraBufferDesc.size = std::max(targetSize, sizeof(Shader::Camera)); // Ensure at least 1 entry to avoid null buffers
            cameraBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferSrc | GraphicsBufferUsage_TransferDst;

            GraphicsHandle<GraphicsBuffer> newCameraBuffer = _graphicsDevice->CreateBuffer(cameraBufferDesc);
            if (_cameraBuffer.buffer != nullptr) {
                commandBuffer->CopyBufferToBuffer(_cameraBuffer.buffer.Get(), newCameraBuffer.Get(), _cameraBuffer.size, 0, 0);
            }

            // Set new buffer data
            _cameraBuffer.buffer = newCameraBuffer;
            _cameraBuffer.size = cameraBufferDesc.size;
        }

        size_t const requiredRenderObjectBufferSize = GetRenderObjectBufferSize() * _framesInFlight;
        if (requiredRenderObjectBufferSize > _renderObjectBuffer.size || _renderObjectBuffer.buffer == nullptr)
        {
            size_t const targetSize = std::max(requiredRenderObjectBufferSize, BufferGrowthFactor * _renderObjectBuffer.size);
            GraphicsBufferDesc renderObjectBufferDesc{};
            renderObjectBufferDesc.heapType = GraphicsHeapType_Default;
            renderObjectBufferDesc.size = std::max(targetSize, sizeof(Shader::RenderObject)); // Ensure at least 1 entry to avoid null buffers
            renderObjectBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferSrc | GraphicsBufferUsage_TransferDst;

            GraphicsHandle<GraphicsBuffer> newRenderObjectBuffer = _graphicsDevice->CreateBuffer(renderObjectBufferDesc);
            if (_renderObjectBuffer.buffer != nullptr) {
                commandBuffer->CopyBufferToBuffer(_renderObjectBuffer.buffer.Get(), newRenderObjectBuffer.Get(), _renderObjectBuffer.size, 0, 0);
            }

            // Set new buffer data
            _renderObjectBuffer.buffer = newRenderObjectBuffer;
            _renderObjectBuffer.size = renderObjectBufferDesc.size;
        }
    }
} // namespace Bonsai

