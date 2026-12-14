cmake_minimum_required(VERSION 3.28)
project("Bonsai Engine" VERSION 0.1.0)
enable_testing()

# Project options
option(BONSAI_BUILD_TESTS "Build unit tests for Bonsai" ON)

# Include cmake helpers
include(cmake/dependencies.cmake)
include(cmake/helpers.cmake)

# Find dependencies
find_package(cereal CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(EnTT CONFIG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(slang CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(Stb REQUIRED)
find_package(tinyobjloader CONFIG REQUIRED)
find_package(volk CONFIG REQUIRED)

# Set up Bonsai Core library target
add_library(BonsaiCore STATIC)
add_library(Bonsai::Core ALIAS BonsaiCore)
target_extended_warnings(BonsaiCore)
target_sources(BonsaiCore
    PUBLIC FILE_SET HEADERS
    BASE_DIRS src
    FILES
        src/Core/Filesystem.hpp
        src/Core/Hash.hpp
        src/Core/HighResTimer.hpp
        src/Core/Logger.hpp
        src/Core/Memory.hpp
        src/Core/PlatformDefines.hpp
    PRIVATE
        src/Core/Filesystem.cpp
        src/Core/Logger.cpp
        src/Core/HighResTimer.cpp
)
target_compile_features(BonsaiCore
    PRIVATE
        cxx_std_17
)
target_link_libraries(BonsaiCore
    PUBLIC
        spdlog::spdlog
)

# Set up Bonsai Gfx library target
add_library(BonsaiGfx STATIC)
add_library(Bonsai::Gfx ALIAS BonsaiGfx)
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
        Bonsai::Core
        SDL3::SDL3
        slang::slang
)

# Set up Bonsai Math lib
add_library(BonsaiMath STATIC)
add_library(Bonsai::Math ALIAS BonsaiMath)
target_extended_warnings(BonsaiMath)
target_sources(BonsaiMath
    PUBLIC FILE_SET HEADERS
    BASE_DIRS src
    FILES
        src/Math/Math.hpp
    PRIVATE
        src/Math/Math.cpp
)
target_compile_features(BonsaiMath
    PRIVATE
        cxx_std_17
)
target_link_libraries(BonsaiMath
    PUBLIC
        glm::glm
)

# Set up bonsai library target
add_library(BonsaiEngineLib STATIC)
add_library(BonsaiEngine::Lib ALIAS BonsaiEngineLib)
target_extended_warnings(BonsaiEngineLib)
target_sources(BonsaiEngineLib
    PUBLIC
    FILE_SET HEADERS
    BASE_DIRS src
    FILES
        src/Assets/AssetHandle.hpp
        src/Assets/AssetHandle.inl
        src/Assets/AssetImporter.hpp
        src/Assets/AssetManager.hpp
        src/Assets/AssetManager.inl
        src/Assets/AssetType.hpp
        src/Assets/Material.hpp
        src/Assets/Mesh.hpp
        src/Assets/Texture.hpp
        src/Input/InputManager.hpp
        src/Camera/Camera.hpp
        src/Rendering/RenderManager.hpp
        src/Rendering/RenderQueue.hpp
        src/Rendering/RenderTypes.hpp
        src/Rendering/RenderWorld.hpp
        src/Rendering/Interop/ShaderTypes.hpp
        src/Rendering/Renderer/GeometryCache.hpp
        src/Rendering/Renderer/MaterialCache.hpp
        src/Rendering/Renderer/ShaderCache.hpp
        src/Rendering/Renderer/TextureCache.hpp
        src/Rendering/Renderer/UploadPool.hpp
        src/Scene/Scene.hpp
        src/Scene/SceneManager.hpp
        src/Services/ServiceLocator.hpp
        src/Components/CameraComponent.hpp
        src/Components/MeshComponent.hpp
        src/Components/ParentComponent.hpp
        src/Components/TransformComponent.hpp
        src/Systems/ECSSystem.hpp
        src/Systems/SystemRegistry.hpp
        src/Systems/InitSystems/CameraInitSystem.hpp
        src/Systems/TickSystems/CameraControllerSystem.hpp
        src/Systems/ExtractSystems/SyncRenderWorldSystem.hpp
        src/Systems/PreRenderSystems/UploadGeometrySystem.hpp
        src/Systems/PreRenderSystems/UploadMaterialSystem.hpp
        src/Systems/PreRenderSystems/UploadRenderWorldSystem.hpp
        src/Systems/PreRenderSystems/UploadTextureSystem.hpp
        src/Systems/RenderSystems/GeometryRenderSystem.hpp
        src/Application/FileDropHandler.hpp
        src/Application.hpp
    PRIVATE
        src/Assets/AssetImporter.cpp
        src/Assets/Material.cpp
        src/Assets/Mesh.cpp
        src/Assets/Texture.cpp
        src/Assets/Importers/StbImageTextureImporter.cpp
        src/Assets/Importers/StbImageTextureImporter.hpp
        src/Assets/Importers/TinyObjMeshImporter.cpp
        src/Assets/Importers/TinyObjMeshImporter.hpp
        src/Input/InputManager.cpp
        src/Camera/Camera.cpp
        src/Rendering/RenderManager.cpp
        src/Rendering/RenderQueue.cpp
        src/Rendering/RenderWorld.cpp
        src/Rendering/Renderer/GeometryCache.cpp
        src/Rendering/Renderer/MaterialCache.cpp
        src/Rendering/Renderer/ShaderCache.cpp
        src/Rendering/Renderer/TextureCache.cpp
        src/Rendering/Renderer/UploadPool.cpp
        src/Scene/Scene.cpp
        src/Scene/SceneManager.cpp
        src/Services/ServiceLocator.cpp
        src/Components/CameraComponent.cpp
        src/Components/MeshComponent.cpp
        src/Components/ParentComponent.cpp
        src/Components/TransformComponent.cpp
        src/Systems/SystemRegistry.cpp
        src/Systems/InitSystems/CameraInitSystem.cpp
        src/Systems/TickSystems/CameraControllerSystem.cpp
        src/Systems/ExtractSystems/SyncRenderWorldSystem.cpp
        src/Systems/PreRenderSystems/UploadGeometrySystem.cpp
        src/Systems/PreRenderSystems/UploadMaterialSystem.cpp
        src/Systems/PreRenderSystems/UploadRenderWorldSystem.cpp
        src/Systems/PreRenderSystems/UploadTextureSystem.cpp
        src/Systems/RenderSystems/GeometryRenderSystem.cpp
        src/Application/FileDropHandler.cpp
        src/Application.cpp
)
target_compile_features(BonsaiEngineLib
    PRIVATE
        cxx_std_17
)
target_link_libraries(BonsaiEngineLib
    PRIVATE
        tinyobjloader::tinyobjloader
    PUBLIC
        Bonsai::Core
        Bonsai::Gfx
        Bonsai::Math
        cereal::cereal
        EnTT::EnTT
        SDL3::SDL3
)
target_include_directories(BonsaiEngineLib
    PRIVATE
        ${Stb_INCLUDE_DIR}
)

# Set up bonsai engine binary target
add_executable(BonsaiEngine WIN32)
target_copy_runtime_dlls(BonsaiEngine)
target_extended_warnings(BonsaiEngine)
target_sources(BonsaiEngine
    PRIVATE
        src/main.cpp
)
target_compile_features(BonsaiEngine
    PRIVATE
        cxx_std_17
)
target_link_libraries(BonsaiEngine
    PRIVATE
        BonsaiEngine::Lib
)
target_copy_resource_files(BonsaiEngine
    resources/shaders/fullscreen_quad.slang
    resources/shaders/unlit.slang
    resources/shaders/shared/scene_bindings.slang
    resources/shaders/shared/shader_types.slang
    resources/shaders/utils/calculate_tbn.slang
)

if (BONSAI_BUILD_TESTS)
    add_subdirectory(tests)
endif()
