project("BonsaiGfxTests")
enable_testing()

# Find dependencies
find_package(GTest CONFIG REQUIRED)

# Set up test target
add_executable(BonsaiGfxTests)
target_copy_runtime_dlls(BonsaiGfxTests)
target_extended_warnings(BonsaiGfxTests)
target_sources(BonsaiGfxTests
    PRIVATE
        src/GraphicsDeviceTests.cpp
        src/GraphicsHandleTests.cpp
        src/ShaderCompilerTests.cpp
)
target_compile_features(BonsaiGfxTests
    PRIVATE
        cxx_std_17
)
target_link_libraries(BonsaiGfxTests
    PRIVATE
        GTest::gtest
        GTest::gtest_main
        Bonsai::Lib::Gfx
)
target_copy_resource_files(BonsaiGfxTests
    resources/shaders/test_shader.slang
)

# Discover tests
include(GoogleTest)
gtest_discover_tests(BonsaiGfxTests)
