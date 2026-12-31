project(
    "BonsaiEngine"
    VERSION 0.0.1
    LANGUAGES CXX    
)

# Find dependencies
find_package(cereal CONFIG REQUIRED)
find_package(EnTT CONFIG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(Stb REQUIRED)
find_package(tinyobjloader CONFIG REQUIRED)

# Set up Bonsai Engine library target
add_library(BonsaiEngineLib STATIC)
add_library(Bonsai::Lib::Engine ALIAS BonsaiEngineLib)
target_extended_warnings(BonsaiEngineLib)
target_sources(BonsaiEngineLib
    PUBLIC
    FILE_SET HEADERS
    BASE_DIRS src
    FILES
        src/Application.hpp
        src/Application/AppEvent.hpp
        src/Application/AppEventQueue.hpp
        src/Application/AppSubsystem.hpp
        src/Assets/Asset.hpp
        src/Assets/AssetManager.hpp
        src/Assets/AssetManager.inl
        src/Assets/Material.hpp
        src/Assets/Mesh.hpp
        src/Assets/Model.hpp
        src/Assets/Texture.hpp
        src/Assets/Loaders/TextureLoader.hpp
        src/Assets/Loaders/WavefrontMeshLoader.hpp
        src/Assets/Loaders/WavefrontModelLoader.hpp
        src/Components/CameraComponent.hpp
        src/Components/MaterialComponent.hpp
        src/Components/MeshComponent.hpp
        src/Components/NameComponent.hpp
        src/Components/ParentComponent.hpp
        src/Components/RenderComponent.hpp
        src/Components/TransformComponent.hpp
        src/Platform/PlatformManager.hpp
        src/Rendering/RenderHandle.hpp
        src/Rendering/RenderManager.hpp
        src/Rendering/RenderTypes.hpp
        src/Scene/Camera.hpp
        src/Scene/Scene.hpp
        src/Scene/Scene.inl
        src/Scene/SceneManager.hpp
        src/Scene/Transform.hpp
        src/Systems/System.hpp
        src/Systems/SystemScheduler.hpp
    PRIVATE
        src/Application.cpp
        src/Application/AppEventQueue.cpp
        src/Assets/AssetManager.cpp
        src/Assets/Material.cpp
        src/Assets/Mesh.cpp
        src/Assets/Model.cpp
        src/Assets/Texture.cpp
        src/Assets/Loaders/TextureLoader.cpp
        src/Assets/Loaders/WavefrontMeshLoader.cpp
        src/Assets/Loaders/WavefrontModelLoader.cpp
        src/Components/MaterialComponent.cpp
        src/Components/MeshComponent.cpp
        src/Platform/PlatformManager.cpp
        src/Rendering/RenderManager.cpp
        src/Scene/Camera.cpp
        src/Scene/Scene.cpp
        src/Scene/SceneManager.cpp
        src/Scene/Transform.cpp
        src/Systems/SystemScheduler.cpp
)
target_compile_features(BonsaiEngineLib
    PRIVATE
        cxx_std_17
)
target_link_libraries(BonsaiEngineLib
    PRIVATE
        SDL3::SDL3
        tinyobjloader::tinyobjloader
    PUBLIC
        Bonsai::Lib::Core
        Bonsai::Lib::Gfx
        Bonsai::Lib::Math
        cereal::cereal
        EnTT::EnTT
)
target_include_directories(BonsaiEngineLib
    PRIVATE
        ${Stb_INCLUDE_DIR}
)

# Set up Bonsai Engine binary target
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
        Bonsai::Lib::Engine
        SDL3::SDL3
)
target_copy_resource_files(BonsaiEngine)


if (BONSAI_BUILD_TESTS)
    add_subdirectory(test)
endif()
