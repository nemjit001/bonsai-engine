cmake_minimum_required(VERSION 3.28)
project("Bonsai Engine")
enable_testing()

# Project options
option(BONSAI_BUILD_TESTS "Build unit tests for Bonsai" ON)

# Include cmake helpers
include(cmake/dependencies.cmake)
include(cmake/helpers.cmake)

# Add sub projects
add_subdirectory(lib/bonsai-core)
add_subdirectory(lib/bonsai-gfx)
add_subdirectory(lib/bonsai-math)
add_subdirectory(bin/bonsai-engine)
