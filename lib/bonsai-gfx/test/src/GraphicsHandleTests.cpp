#include <gtest/gtest.h>
#include "Gfx/GraphicsHandle.hpp"
#include "Gfx/Internal/GraphicsTypesInternal.hpp"

TEST(GraphicsHandleTests, TestNullHandle)
{
    Bonsai::GraphicsHandle<Bonsai::GraphicsResource> const handle = nullptr;
    EXPECT_EQ(handle.GetRefCount(), 0);
    EXPECT_EQ(handle.Get(), nullptr);
    EXPECT_EQ(handle, nullptr);
    EXPECT_EQ(!handle, handle == nullptr);
}

TEST(GraphicsHandleTests, TestTrivialHandle)
{
    Bonsai::GraphicsHandle<Bonsai::GraphicsResource> const handle = Bonsai::GraphicsHandle<Bonsai::GraphicsResource>(new Bonsai::GraphicsResource{});
    EXPECT_EQ(handle.GetRefCount(), 1);
    EXPECT_NE(handle.Get(), nullptr);
    EXPECT_NE(handle, nullptr);
    EXPECT_FALSE(!handle);

    // Test scoping rules
    {
        auto const handleCopy = handle;
        EXPECT_EQ(handleCopy.GetRefCount(), 2);
        EXPECT_NE(handleCopy.Get(), nullptr);
        EXPECT_NE(handleCopy, nullptr);
    }

    EXPECT_EQ(handle.GetRefCount(), 1);
}

TEST(GraphicsHandleTests, TestVectorOfHandles)
{
    // Create a vector of copies to the same handle
    constexpr size_t HandleCount = 1024;
    std::vector<Bonsai::GraphicsHandle<Bonsai::GraphicsResource>> handles(HandleCount);
    handles[0] = Bonsai::GraphicsHandle<Bonsai::GraphicsResource>(new Bonsai::GraphicsResource{});
    for (size_t i = 1; i < HandleCount; i++) {
        handles[i] = handles[0];
    }

    // Test element refcount correctness
    EXPECT_EQ(handles.front().GetRefCount(), HandleCount);
    EXPECT_EQ(handles.front().Get(), handles.back().Get());

    // Test scoping rules for copies
    {
        auto const handlesCopy = handles;
        EXPECT_EQ(handlesCopy.front().GetRefCount(), 2 * HandleCount);
        EXPECT_EQ(handlesCopy.front().Get(), handles.front().Get());
    }

    EXPECT_EQ(handles.front().GetRefCount(), HandleCount);

    // Test clearing of vector data
    auto const lastCopy = handles.front();
    handles.clear();
    EXPECT_EQ(lastCopy.GetRefCount(), 1);
}
