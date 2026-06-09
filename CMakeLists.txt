cmake_minimum_required(VERSION 3.28)
project(CMakeSFMLProject LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# -------------------------
# SFML (zostaje do renderu symulacji)
# -------------------------
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.1
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM
)

# -------------------------
# GLFW (okno dla ImGui)
# -------------------------
FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.3.9
)

# -------------------------
# ImGui
# -------------------------
FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG docking
)

FetchContent_MakeAvailable(SFML glfw imgui)

# -------------------------
# ImGui static library
# -------------------------
add_library(imgui_lib STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp

        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui_lib PUBLIC
        ${imgui_SOURCE_DIR}
        ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(imgui_lib PUBLIC glfw)

# OpenGL systemowy
find_package(OpenGL REQUIRED)

# -------------------------
# Twoja aplikacja
# -------------------------
add_executable(main
        src/main.cpp
        src/App.cpp
        src/App.h
        src/simulation/SandSimulation.cpp
        src/simulation/SandSimulation.h
        src/simulation/Particle.h
        src/settings/Settings.h
        src/UI/GridShape.h
        src/UI/GridShape.cpp
        src/UI/SimulationImage.cpp
        src/UI/SimulationImage.h
        src/utils/Utils.cpp
        src/utils/Utils.h
)

target_compile_features(main PRIVATE cxx_std_20)

target_link_libraries(main PRIVATE
        SFML::Graphics
        imgui_lib
        OpenGL::GL
)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT main)