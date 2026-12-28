project("BonsaiGfx"
    VERSION 0.1.0
    LANGUAGES CXX
)

# Find dependencies
find_package(SDL3 CONFIG REQUIRED)
find_package(slang CONFIG REQUIRED)
find_package(volk CONFIG REQUIRED)

# Set up Bonsai Gfx library target
add_library(BonsaiGfx STATIC)
add_library(Bonsai::Lib::Gfx ALIAS BonsaiGfx)
target_extended_warnings(BonsaiGfx)
target_sources(BonsaiGfx
    PUBLIC FILE_SET HEADERS
    BASE_DIRS src
    FILES
        src/Gfx/BonsaiGraphics.hpp
        src/Gfx/GraphicsCommandBuffer.hpp
        src/Gfx/GraphicsDevice.hpp
        src/Gfx/GraphicsHandle.hpp
        src/Gfx/GraphicsHandle.inl
        src/Gfx/GraphicsTypes.hpp
        src/Gfx/ShaderCompiler.hpp
    PRIVATE
        src/Gfx/GraphicsDevice.cpp
        src/Gfx/ShaderCompiler.cpp
        src/Gfx/Internal/GraphicsCommandBufferImpl.cpp
        src/Gfx/Internal/GraphicsCommandBufferImpl.hpp
        src/Gfx/Internal/GraphicsCommandBufferPool.cpp
        src/Gfx/Internal/GraphicsCommandBufferPool.hpp
        src/Gfx/Internal/GraphicsCommands.hpp
        src/Gfx/Internal/GraphicsDeviceImpl.cpp
        src/Gfx/Internal/GraphicsDeviceImpl.hpp
        src/Gfx/Internal/GraphicsTypesInternal.cpp
        src/Gfx/Internal/GraphicsTypesInternal.hpp
        src/Gfx/Vulkan/VulkanCommandRecorder.cpp
        src/Gfx/Vulkan/VulkanCommandRecorder.hpp
        src/Gfx/Vulkan/VulkanDescriptorSetAllocator.cpp
        src/Gfx/Vulkan/VulkanDescriptorSetAllocator.hpp
        src/Gfx/Vulkan/VulkanGraphicsDevice.cpp
        src/Gfx/Vulkan/VulkanGraphicsDevice.hpp
        src/Gfx/Vulkan/VulkanGraphicsHelpers.cpp
        src/Gfx/Vulkan/VulkanGraphicsHelpers.hpp
        src/Gfx/Vulkan/VulkanGraphicsTypes.cpp
        src/Gfx/Vulkan/VulkanGraphicsTypes.hpp
        src/Gfx/Vulkan/VulkanObjectFactory.cpp
        src/Gfx/Vulkan/VulkanObjectFactory.hpp
        src/Gfx/Vulkan/VulkanRenderContext.cpp
        src/Gfx/Vulkan/VulkanRenderContext.hpp
        src/Gfx/Vulkan/VulkanTransferContext.cpp
        src/Gfx/Vulkan/VulkanTransferContext.hpp
        src/Gfx/Vulkan/VulkanSwapchain.cpp
        src/Gfx/Vulkan/VulkanSwapchain.hpp
)
target_compile_features(BonsaiGfx
    PRIVATE
        cxx_std_17
)
target_link_libraries(BonsaiGfx
    PRIVATE
        volk::volk_headers
    PUBLIC
        Bonsai::Lib::Core
        SDL3::SDL3
        slang::slang
)

if (BONSAI_BUILD_TESTS)
    add_subdirectory(test)
endif()
