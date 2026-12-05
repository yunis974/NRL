cmake_minimum_required(VERSION 3.20)

project(NodeRenderingLibrary
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# -Wno-missing-field-initializers: the API uses designated initializers
# like Transform{ .scale{600, 400} } where omitted fields keep their default value
set(NRL_WARNINGS -Wall -Wextra -Wno-missing-field-initializers)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL3 REQUIRED IMPORTED_TARGET sdl3)
pkg_check_modules(SDL3_TTF REQUIRED IMPORTED_TARGET sdl3-ttf)
pkg_check_modules(SDL3_IMAGE REQUIRED IMPORTED_TARGET sdl3-image)

# =========================
# Node Rendering Library
# =========================

file(GLOB_RECURSE NRL_SOURCES
    CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
    "${PROJECT_SOURCE_DIR}/include/*.hpp"
)

add_library(nrl ${NRL_SOURCES})

target_include_directories(nrl
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(nrl
    PUBLIC
        PkgConfig::SDL3
        PkgConfig::SDL3_TTF
        PkgConfig::SDL3_IMAGE
)

target_compile_options(nrl PRIVATE ${NRL_WARNINGS})

# =========================
# Example
# =========================

file(GLOB_RECURSE EXAMPLE_SOURCES
    CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/examples/*.cpp"
)

add_executable(nrl_example ${EXAMPLE_SOURCES})

target_link_libraries(nrl_example
    PRIVATE
        nrl
)

target_compile_options(nrl_example PRIVATE ${NRL_WARNINGS})

# copy the assets folder (fonts, images) next to the executable,
# the example looks for "assets/" in the executable directory by default
add_custom_command(TARGET nrl_example POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${PROJECT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:nrl_example>/assets
)
