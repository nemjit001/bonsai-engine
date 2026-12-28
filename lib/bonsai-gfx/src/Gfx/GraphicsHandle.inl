#pragma once
#ifndef BONSAI_GRAPHICS_HANDLE_INL
#define BONSAI_GRAPHICS_HANDLE_INL

#include "Gfx/GraphicsHandle.hpp"

namespace Bonsai
{
    template<typename GraphicsType>
    constexpr GraphicsHandle<GraphicsType>::GraphicsHandle(std::nullptr_t) noexcept
        :
        _ptr(nullptr)
    {
        //
    }

    template<typename GraphicsType>
    template<typename U, std::enable_if<std::is_convertible_v<U, GraphicsType>>>
    constexpr GraphicsHandle<GraphicsType>::GraphicsHandle(U* resource) noexcept
        :
        _ptr(resource)
    {
        //
    }

    template<typename GraphicsType>
    constexpr GraphicsHandle<GraphicsType>::GraphicsHandle(ResourceType* resource) noexcept
        :
        _ptr(resource)
    {
        //
    }

    template<typename GraphicsType>
    GraphicsHandle<GraphicsType>::~GraphicsHandle() noexcept
    {
        InternalReleaseRef();
    }

    template<typename GraphicsType>
    GraphicsHandle<GraphicsType>::GraphicsHandle(GraphicsHandle<GraphicsType> const& other) noexcept
        :
        _ptr(other._ptr)
    {
        InternalAddRef();
    }
    
    template<typename GraphicsType>
    GraphicsHandle<GraphicsType>& GraphicsHandle<GraphicsType>::operator=(GraphicsHandle<GraphicsType> const& other) noexcept
    {
        if (*this == other) {
            return *this;
        }

        this->InternalReleaseRef();
        this->_ptr = other._ptr;
        this->InternalAddRef();
        return *this;
    }

    template<typename GraphicsType>
    template<typename U, std::enable_if<std::is_convertible_v<U, GraphicsType>>>
    GraphicsHandle<GraphicsType>::GraphicsHandle(GraphicsHandle<U> const& other) noexcept
        :
        _ptr(other._ptr)
    {
        InternalAddRef();
    }
    
    template<typename GraphicsType>
    template<typename U, std::enable_if<std::is_convertible_v<U, GraphicsType>>>
    GraphicsHandle<GraphicsType>& GraphicsHandle<GraphicsType>::operator=(GraphicsHandle<U> const& other) noexcept
    {
        if (*this == other) {
            return *this;
        }

        this->InternalReleaseRef();
        this->_ptr = other._ptr;
        this->InternalAddRef();
        return *this;
    }

    template<typename GraphicsType>
    void GraphicsHandle<GraphicsType>::Reset()
    {
        InternalReleaseRef();
        _ptr = nullptr;
    }

    template<typename GraphicsType>
    constexpr GraphicsType* GraphicsHandle<GraphicsType>::Get() const noexcept
    {
        return _ptr;
    }

    template<typename GraphicsType>
    [[nodiscard]] uint32_t GraphicsHandle<GraphicsType>::GetRefCount() const noexcept
    {
        if (_ptr != nullptr) {
            return reinterpret_cast<IUnknownGraphicsResource*>(_ptr)->GetRefCount();
        }

        return 0;
    }

    template<typename GraphicsType>
    constexpr GraphicsType** GraphicsHandle<GraphicsType>::operator&() noexcept
    {
        return &_ptr;
    }

    template<typename GraphicsType>
    constexpr GraphicsType* GraphicsHandle<GraphicsType>::operator->() noexcept
    {
        return _ptr;
    }

    template<typename GraphicsType>
    constexpr GraphicsType* const* GraphicsHandle<GraphicsType>::operator&() const noexcept
    {
        return &_ptr;
    }

    template<typename GraphicsType>
    constexpr GraphicsType const* GraphicsHandle<GraphicsType>::operator->() const noexcept
    {
        return _ptr;
    }

    template<typename GraphicsType>
    constexpr bool GraphicsHandle<GraphicsType>::operator==(GraphicsHandle<GraphicsType> const& other) const noexcept
    {
        return this->_ptr == other._ptr;
    }

    template<typename GraphicsType>
    constexpr bool GraphicsHandle<GraphicsType>::operator!=(GraphicsHandle<GraphicsType> const& other) const noexcept
    {
        return this->_ptr != other._ptr;
    }
    
    template<typename GraphicsType>
    constexpr bool GraphicsHandle<GraphicsType>::operator!() const noexcept
    {
        return _ptr == nullptr;
    }

    template<typename GraphicsType>
    void GraphicsHandle<GraphicsType>::InternalAddRef()
    {
        if (_ptr != nullptr) {
            reinterpret_cast<IUnknownGraphicsResource*>(_ptr)->AddRef();
        }
    }

    template<typename GraphicsType>
    void GraphicsHandle<GraphicsType>::InternalReleaseRef()
    {
        if (_ptr != nullptr) {
            reinterpret_cast<IUnknownGraphicsResource*>(_ptr)->ReleaseRef();
        }
    }
} // namespace Bonsai

#endif //BONSAI_GRAPHICS_HANDLE_INL
