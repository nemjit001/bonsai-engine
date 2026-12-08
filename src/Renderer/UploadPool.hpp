#pragma once
#ifndef BONSAI_UPLOAD_POOL_HPP
#define BONSAI_UPLOAD_POOL_HPP

#include <optional>
#include <Core/Memory.hpp>
#include <Gfx/BonsaiGraphics.hpp>

namespace Bonsai
{
    using UploadMarker = size_t;

    /// @brief The UploadPool manages render resource uploads using a ring buffer.
    class UploadPool
    {
    private:
        UploadPool(GraphicsDevice* graphicsDevice, GraphicsHandle<GraphicsBuffer> const& uploadBuffer);

    public:
        UploadPool(UploadPool const&) = delete;
        UploadPool& operator=(UploadPool const&) = delete;

        UploadPool(UploadPool&&) = default;
        UploadPool& operator=(UploadPool&&) = default;

        /// @brief Upload buffer size in megabytes.
        static constexpr size_t UploadBufferSize = 64_MiB;

        /// @brief Initialize the upload pool.
        /// @param graphicsDevice Graphics device to use for the upload pool.
        /// @return A boolean indicating success.
        static std::optional<UploadPool> Create(GraphicsDevice* graphicsDevice);

        /// @brief Get the current marker position.
        /// @return A marker to the end of the active upload region.
        UploadMarker GetUploadMarker();

        /// @brief Free the active region up to the marker.
        /// @param marker Marker to use.
        void FreeToUploadMarker(UploadMarker marker);

        /// @brief Upload data to a target buffer.
        /// @param commandBuffer Command buffer to use for transfer commands.
        /// @param target Target buffer.
        /// @param data Data pointer.
        /// @param size Size of the data in bytes.
        /// @param offset Offset into the target buffer.
        bool UploadToBuffer(GraphicsCommandBuffer* commandBuffer, GraphicsBuffer* target, void const* data, size_t size, size_t offset);

    private:
        /// @brief Get the available upload size in bytes.
        /// @return The upload size in bytes that's still unused.
        size_t GetAvailableSize() const;

        /// @brief Check if an upload request is supported by the current ringbuffer state.
        /// @param size Size of the requested upload.
        /// @return `true` if the upload is supported.
        bool IsUploadSupported(size_t size) const;

        /// @brief Copy data to the upload buffer, incrementing the buffer pointer to the appropriate next position.
        /// @param data Data to copy.
        /// @param size Size of the data region to copy.
        /// @return The start offset of the data region in the upload buffer.
        size_t CopyToUploadBuffer(void const* data, size_t size);

    private:
        GraphicsDevice* _graphicsDevice = nullptr;
        GraphicsHandle<GraphicsBuffer> _uploadBuffer = nullptr;
        size_t _uploadStartOffset = 0;
        size_t _uploadBufferPointer = 0;
    };
} // namespace Bonsai

#endif //BONSAI_UPLOAD_POOL_HPP
