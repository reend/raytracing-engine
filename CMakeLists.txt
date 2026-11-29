cmake_minimum_required(VERSION 3.20)

project(raytracing-engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 REQUIRED CONFIG)

add_executable(${PROJECT_NAME}
    src/main.cpp

    src/app/Application.cpp

    src/core/Framebuffer.cpp

    src/platform/Window.cpp
    src/platform/Input.cpp
    src/platform/Timer.cpp

    src/raycasting/Map.cpp
    src/raycasting/Player.cpp
    src/raycasting/Raycasting.cpp
    src/raycasting/Ray.cpp

    src/raytracing/Sphere.cpp
    src/raytracing/Camera.cpp
    src/raytracing/Raytracing.cpp
    src/raytracing/Plane.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE src)

target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3)

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)