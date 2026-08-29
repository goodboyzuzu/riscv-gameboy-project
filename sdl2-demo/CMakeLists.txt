cmake_minimum_required(VERSION 3.20)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(sdl_demo LANGUAGES C)
endif()

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)

add_executable(sdl_demo
    main.c
)

target_include_directories(sdl_demo PRIVATE
    ${SDL2_INCLUDE_DIRS}
)

target_link_directories(sdl_demo PRIVATE
    ${SDL2_LIBRARY_DIRS}
)

target_link_libraries(sdl_demo PRIVATE
    ${SDL2_LIBRARIES}
)

target_compile_options(sdl_demo PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
