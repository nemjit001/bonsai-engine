project("BonsaiCore"
    VERSION 0.0.1
    LANGUAGES CXX
)

# Find dependencies
find_package(spdlog CONFIG REQUIRED)

# Set up Bonsai Core library target
add_library(BonsaiCore STATIC)
add_library(Bonsai::Lib::Core ALIAS BonsaiCore)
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

if (BONSAI_BUILD_TESTS)
    add_subdirectory(test)
endif()

