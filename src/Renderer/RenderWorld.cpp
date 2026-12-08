#include "RenderWorld.hpp"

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

        CameraId const cameraId = _maxCameraId;
        _entityToCamera.insert({ entity, cameraId });
        _maxCameraId += 1;

        _cameras.resize(_maxCameraId);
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

        RenderObjectId const renderObjectId = _maxRenderObjectId;
        _entityToRenderObject.insert({ entity, renderObjectId });
        _maxRenderObjectId += 1;

        _renderObjects.resize(_maxRenderObjectId);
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

    CameraId RenderWorld::GetCameraId(entt::entity const& entity) const
    {
        auto const iter = _entityToCamera.find(entity);
        if (iter == _entityToCamera.end()) {
            return INVALID_CAMERA_ID;
        }

        return iter->second;
    }

    RenderObjectId RenderWorld::GetRenderObjectId(entt::entity const& entity) const
    {
        auto const iter = _entityToRenderObject.find(entity);
        if (iter == _entityToRenderObject.end()) {
            return INVALID_RENDER_OBJECT_ID;
        }

        return iter->second;
    }

    void RenderWorld::SetCameraData(entt::entity const& entity, Shader::Camera const& data)
    {
        auto const iter = _entityToCamera.find(entity);
        if (iter == _entityToCamera.end()) {
            return;
        }

        CameraId const cameraId = iter->second;
        _cameras[cameraId] = data;
    }
        
    void RenderWorld::SetRenderObjectData(entt::entity const& entity, Shader::RenderObject const& data)
    {
        auto const iter = _entityToRenderObject.find(entity);
        if (iter == _entityToRenderObject.end()) {
            return;
        }

        RenderObjectId const renderObjectId = iter->second;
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
        // Adjust buffer sizes to account for frame buffering
        size_t const requiredCameraBufferSize = GetCameraBufferSize() * _framesInFlight;
        size_t const requiredRenderObjectBufferSize = GetRenderObjectBufferSize() * _framesInFlight;
        if (requiredCameraBufferSize > _cameraBuffer.size || _cameraBuffer.buffer == nullptr)
        {
            GraphicsBufferDesc cameraBufferDesc{};
            cameraBufferDesc.heapType = GraphicsHeapType_Default;
            cameraBufferDesc.size = std::max(requiredCameraBufferSize, sizeof(Shader::Camera)); // Ensure at least 1 entry to avoid null buffers
            cameraBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferDst;

            _cameraBuffer.buffer = _graphicsDevice->CreateBuffer(cameraBufferDesc);
            _cameraBuffer.size = cameraBufferDesc.size;
        }

        if (requiredRenderObjectBufferSize > _renderObjectBuffer.size || _renderObjectBuffer.buffer == nullptr)
        {
            GraphicsBufferDesc renderObjectBufferDesc{};
            renderObjectBufferDesc.heapType = GraphicsHeapType_Default;
            renderObjectBufferDesc.size = std::max(requiredRenderObjectBufferSize, sizeof(Shader::RenderObject)); // Ensure at least 1 entry to avoid null buffers
            renderObjectBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferDst;

            _renderObjectBuffer.buffer = _graphicsDevice->CreateBuffer(renderObjectBufferDesc);
            _renderObjectBuffer.size = renderObjectBufferDesc.size;
        }

        // Upload scene data
        size_t const cameraBufferSize = GetCameraBufferSize();
        size_t const cameraBufferOffset = cameraBufferSize * frameOffset;
        uploadPool.UploadToBuffer(commandBuffer, _cameraBuffer.buffer.Get(), _cameras.data(), cameraBufferSize, cameraBufferOffset);

        size_t const renderObjectBufferSize = GetRenderObjectBufferSize();
        size_t const renderObjectBufferOffset = renderObjectBufferSize * frameOffset;
        uploadPool.UploadToBuffer(commandBuffer, _renderObjectBuffer.buffer.Get(), _renderObjects.data(), renderObjectBufferSize, renderObjectBufferOffset);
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
} // namespace Bonsai

