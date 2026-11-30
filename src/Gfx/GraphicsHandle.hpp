#pragma once
#ifndef BONSAI_GRAPHICS_HANDLE_HPP
#define BONSAI_GRAPHICS_HANDLE_HPP

#include <type_traits>

namespace Bonsai
{
    /// @brief Interusively refcounted graphics resource interface.
    class IUnknownGraphicsResource
    {
    public:
        /// @brief Add a reference to the refcount.
        virtual void AddRef() = 0;

        /// @brief Release a reference from the refcount.
        virtual void ReleaseRef() = 0;

        /// @brief Get the (stale) refcount.
        /// @return The stale refcount.
        virtual uint32_t GetRefCount() const = 0;
    };

    template<typename GraphicsType>
    class GraphicsHandle
    {
    public:
        using ResourceType = GraphicsType;

        constexpr GraphicsHandle() = default;
        constexpr GraphicsHandle(std::nullptr_t) noexcept;
        template<typename U, std::enable_if<std::is_convertible_v<U, GraphicsType>>>
        explicit constexpr GraphicsHandle(U* resource) noexcept;
        explicit constexpr GraphicsHandle(ResourceType* resource) noexcept;

        ~GraphicsHandle() noexcept;

        GraphicsHandle(GraphicsHandle<GraphicsType> const& other) noexcept;
        GraphicsHandle<GraphicsType>& operator=(GraphicsHandle<GraphicsType> const& other) noexcept;

        template<typename U, std::enable_if<std::is_convertible_v<U, GraphicsType>>>
        GraphicsHandle(GraphicsHandle<U> const& other) noexcept;
        template<typename U, std::enable_if<std::is_convertible_v<U, GraphicsType>>>
        GraphicsHandle<GraphicsType>& operator=(GraphicsHandle<U> const& other) noexcept;

        /// @brief Reset the resource pointer to nullptr.
        void Reset();

        /// @brief Get the internally refcounted resource.
        /// @return The resource.
        [[nodiscard]] constexpr GraphicsType* Get() const noexcept;

        /// @brief Get the internally stored refcount for the resource.
        /// @return The (stale) refcount for the resource.
        [[nodiscard]] uint32_t GetRefCount() const noexcept;

        constexpr GraphicsType** operator&() noexcept;
        constexpr GraphicsType* operator->() noexcept;
        constexpr GraphicsType* const* operator&() const noexcept;
        constexpr GraphicsType const* operator->() const noexcept;
        
        constexpr bool operator==(GraphicsHandle<GraphicsType> const& other) const noexcept;
        constexpr bool operator!=(GraphicsHandle<GraphicsType> const& other) const noexcept;
        constexpr bool operator!() const noexcept;

    private:
        /// @brief Add a reference to the internal refcounted pointer.
        void InternalAddRef();

        /// @brief Release a reference from the internal refcounted pointer.
        void InternalReleaseRef();

    private:
        ResourceType* _ptr = nullptr;
    };
} // namespace Bonsai

#include "GraphicsHandle.inl"
#endif //BONSAI_GRAPHICS_HANDLE_HPP
