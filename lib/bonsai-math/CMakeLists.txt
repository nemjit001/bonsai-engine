project("BonsaiMath"
    VERSION 0.0.1
    LANGUAGES CXX
)

# Find dependencies
find_package(glm CONFIG REQUIRED)

# Set up Bonsai Math library target
add_library(BonsaiMath STATIC)
add_library(Bonsai::Lib::Math ALIAS BonsaiMath)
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
