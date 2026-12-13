project("Bonsai Engine Test")
enable_testing()

# Find dependencies
find_package(GTest CONFIG REQUIRED)

# Set up test target
add_executable(BonsaiEngineTests)
target_copy_runtime_dlls(BonsaiEngineTests)
target_extended_warnings(BonsaiEngineTests)
target_sources(BonsaiEngineTests
    PRIVATE
    FILE_SET HEADERS
    BASE_DIRS src/
    FILES
        src/Renderer/Fixtures/RenderTests.hpp
    PRIVATE
        src/SanityTests.cpp
        src/Gfx/GraphicsDeviceTests.cpp
        src/Gfx/GraphicsHandleTests.cpp
        src/Gfx/ShaderCompilerTests.cpp
        src/Assets/AssetManagerTests.cpp
        src/Assets/MeshTests.cpp
        src/Input/InputManagerTests.cpp
        src/Camera/CameraTests.cpp
        src/Renderer/Storage/GeometryCacheTests.cpp
        src/Renderer/Storage/MaterialCacheTests.cpp
        src/Renderer/Storage/ShaderCacheTests.cpp
        src/Renderer/Storage/TextureCacheTests.cpp
        src/Systems/SystemRegistryTests.cpp
)
target_compile_features(BonsaiEngineTests
    PRIVATE
        cxx_std_17
)
target_link_libraries(BonsaiEngineTests
    PRIVATE
        GTest::gtest
        GTest::gmock
        GTest::gtest_main
        BonsaiEngine::Lib
)
target_copy_resource_files(BonsaiEngineTests
    resources/assets/awesomeface.png
    resources/assets/cube.obj
    resources/shaders/test_shader.slang
)

# Discover tests
include(GoogleTest)
gtest_discover_tests(BonsaiEngineTests)
