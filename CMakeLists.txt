cmake_minimum_required(VERSION 3.28)
project(ParticleSandbox LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# The simulation is noticeably slower without optimisations, so build Release by default.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

include(FetchContent)

# -------------------------
# SFML: window, input, rendering
# -------------------------
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.1
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM
)
FetchContent_MakeAvailable(SFML)

# -------------------------
# Dear ImGui: control panel
# -------------------------
FetchContent_Declare(imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG v1.91.9b
        GIT_SHALLOW ON
)
FetchContent_MakeAvailable(imgui)

# -------------------------
# ImGui-SFML: draws ImGui inside the SFML window (one window, one loop, no GLFW)
# -------------------------
set(IMGUI_DIR ${imgui_SOURCE_DIR})
set(IMGUI_SFML_FIND_SFML OFF)
set(IMGUI_SFML_IMGUI_DEMO OFF)
FetchContent_Declare(imgui-sfml
        GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
        GIT_TAG v3.0
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM
)
FetchContent_MakeAvailable(imgui-sfml)

# -------------------------
# Application
# -------------------------
add_executable(main
        src/main.cpp
        src/App.cpp
        src/App.h
        src/settings/Settings.h
        src/simulation/Material.h
        src/simulation/Random.h
        src/simulation/Reactions.h
        src/simulation/Scenes.cpp
        src/simulation/Scenes.h
        src/simulation/Simulation.cpp
        src/simulation/Simulation.h
        src/UI/ParticleColors.cpp
        src/UI/ParticleColors.h
        src/UI/SimulationRenderer.cpp
        src/UI/SimulationRenderer.h
)

target_compile_features(main PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(main PRIVATE /W4 /permissive- /utf-8)  # UI texts are UTF-8
else()
    target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic)
endif()

target_link_libraries(main PRIVATE ImGui-SFML::ImGui-SFML SFML::Graphics)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT main)
