project("BonsaiCoreTests")
enable_testing()

# Find dependencies
find_package(GTest CONFIG REQUIRED)

# Set up test target
add_executable(BonsaiCoreTests)
target_copy_runtime_dlls(BonsaiCoreTests)
target_extended_warnings(BonsaiCoreTests)
target_sources(BonsaiCoreTests
    PRIVATE
        src/SanityTests.cpp
)
target_compile_features(BonsaiCoreTests
    PRIVATE
        cxx_std_17
)
target_link_libraries(BonsaiCoreTests
    PRIVATE
        GTest::gtest
        GTest::gtest_main
        Bonsai::Lib::Core
)

# Discover tests
include(GoogleTest)
gtest_discover_tests(BonsaiCoreTests)
