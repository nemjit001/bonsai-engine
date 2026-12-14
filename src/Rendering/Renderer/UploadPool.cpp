#include "UploadPool.hpp"

#include <Core/Logger.hpp>

namespace Bonsai
{
    UploadPool::UploadPool(GraphicsDevice* graphicsDevice, GraphicsHandle<GraphicsBuffer> const& uploadBuffer)
        :
        _graphicsDevice(graphicsDevice),
        _uploadBuffer(uploadBuffer)
    {
        //
    }

    std::optional<UploadPool> UploadPool::Create(GraphicsDevice* graphicsDevice)
    {
        if (graphicsDevice == nullptr) {
            return {};
        }

        GraphicsBufferDesc uploadBufferDesc{};
        uploadBufferDesc.heapType = GraphicsHeapType_Upload;
        uploadBufferDesc.size = UploadBufferSize;
        uploadBufferDesc.usage = GraphicsBufferUsage_TransferSrc;

        GraphicsHandle<GraphicsBuffer> uploadBuffer = graphicsDevice->CreateBuffer(uploadBufferDesc);
        if (uploadBuffer == nullptr) {
            return {};
        }

        return UploadPool(graphicsDevice, uploadBuffer);
    }

    UploadMarker UploadPool::GetUploadMarker()
    {
        // The current upload buffer pointer marks the start of the new upload region
        return _uploadBufferPointer;
    }

    void UploadPool::FreeToUploadMarker(UploadMarker marker)
    {
        // Bump start offset to marker
        _uploadStartOffset = marker;
    }

    bool UploadPool::UploadToBuffer(
        GraphicsCommandBuffer* commandBuffer,
        GraphicsBuffer* target,
        void const* data,
        size_t size,
        size_t offset
    )
    {
        // Empty copies are not registered
        if (size == 0) {
            return true;
        }

        // Check if we can support the upload
        if (!IsUploadSupported(size))
        {
            size_t const availableSize = GetAvailableSize();
            SPDLOG_WARN("Aborting upload: requested upload size not supported by upload buffer! (requested: {} | available: {})", size, availableSize);
            return false;
        }

        // Copy to target buffer using ringbuffer
        size_t uploadStartOffset = CopyToUploadBuffer(data, size);
        if (uploadStartOffset >= _uploadBufferPointer)
        {
            // Copy partial buffer to target
            size_t const partialSize = UploadBufferSize - uploadStartOffset;
            commandBuffer->CopyBufferToBuffer(_uploadBuffer.Get(), target, partialSize, uploadStartOffset, offset);

            // Reset upload start offset
            uploadStartOffset = 0;

            // Update offset and size
            size = size - partialSize;
            offset += partialSize;
        }

        commandBuffer->CopyBufferToBuffer(_uploadBuffer.Get(), target, size, uploadStartOffset, offset);
        return true;
    }

    bool UploadPool::UploadToTexture(
        GraphicsCommandBuffer* commandBuffer,
        GraphicsTexture* target,
        void const* data,
        size_t bufferRowLength,
        size_t bufferImageHeight,
        GraphicsTextureSubresourceRange const& textureSubresource,
        Offset3D const& textureOffset,
        Extent3D const& textureExtent
    )
    {
        // Empty copies are not registered
        size_t const size = bufferRowLength * bufferImageHeight;
        if (size == 0) {
            return true;
        }

        // Check if we can support the upload
        if (!IsUploadSupported(size))
        {
            size_t const availableSize = GetAvailableSize();
            SPDLOG_WARN("Aborting upload: requested upload size not supported by upload buffer! (requested: {} | available: {})", size, availableSize);
            return false;
        }

        size_t uploadStartOffset = CopyToUploadBuffer(data, size);
        commandBuffer->CopyBufferToTexture(_uploadBuffer.Get(), target, uploadStartOffset, bufferRowLength, bufferImageHeight, textureSubresource, textureOffset, textureExtent);
        return true;
    }
    
    size_t UploadPool::GetAvailableSize() const
    {
        size_t const usedEntries = (_uploadBufferPointer - (_uploadStartOffset + UploadBufferSize)) % UploadBufferSize;
        return UploadBufferSize - usedEntries;
    }

    bool UploadPool::IsUploadSupported(size_t size) const
    {
        size_t const availableSize = GetAvailableSize();
        return size < UploadBufferSize && size < availableSize;
    }

    size_t UploadPool::CopyToUploadBuffer(void const* data, size_t size)
    {
        size_t const uploadBufferStartOffset = _uploadBufferPointer;
        if (_uploadBufferPointer + size >= UploadBufferSize) {
            // Copy partial data to upload buffer
            size_t const partialSize = UploadBufferSize - _uploadBufferPointer;
            _graphicsDevice->CopyToBuffer(_uploadBuffer.Get(), data, partialSize, _uploadBufferPointer);

            // Reset upload buffer pointer to start of upload buffer
            _uploadBufferPointer = 0;

            // Update data and size
            data = reinterpret_cast<void const*>(reinterpret_cast<uintptr_t>(data) + partialSize);
            size = size - partialSize;
        }

        // Copy to upload buffer
        _graphicsDevice->CopyToBuffer(_uploadBuffer.Get(), data, size, _uploadBufferPointer);
        _uploadBufferPointer = (_uploadBufferPointer + size) % UploadBufferSize;
        return uploadBufferStartOffset;
    }
} // namespace Bonsai
