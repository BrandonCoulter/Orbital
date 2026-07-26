cmake_minimum_required(VERSION 3.16)

project(Orbital VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui)

add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl2.cpp
)
target_compile_features(imgui PRIVATE cxx_std_17)
target_include_directories(imgui PUBLIC
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)
target_link_libraries(imgui PUBLIC
    glfw
    OpenGL::GL
)

add_library(orbital_core INTERFACE)
target_include_directories(orbital_core INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/core/include
)

add_library(orbital_shapes INTERFACE)
target_include_directories(orbital_shapes INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/shapes/include
)

add_executable(orbital 
    main.cpp
    core/src/ui.cpp
)
target_compile_features(orbital PRIVATE cxx_std_17)
target_compile_options(orbital PRIVATE
    $<$<CXX_COMPILER_ID:AppleClang,Clang,GNU>:-Wall>
    $<$<CXX_COMPILER_ID:AppleClang,Clang,GNU>:-Wextra>
    $<$<CXX_COMPILER_ID:AppleClang,Clang,GNU>:-Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)
target_link_libraries(orbital PRIVATE
    orbital_core
    orbital_shapes
    imgui
    glfw
    OpenGL::GL
)

if(APPLE)
    target_link_libraries(orbital PRIVATE
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
    )
    target_compile_definitions(orbital PRIVATE GL_SILENCE_DEPRECATION)
endif()