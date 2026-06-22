cmake_minimum_required(VERSION 3.10)

project(PhysarumEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

add_executable(
    PhysarumEngine
    main.cpp
    extern/src/glad.c
)

target_include_directories(
    PhysarumEngine
    PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/extern/include
)

target_link_libraries(
    PhysarumEngine
    PRIVATE
    OpenGL::GL
    glfw
)