cmake_minimum_required(VERSION 3.20)

project(wsl_demo LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(hello
    main.c
)

target_compile_options(hello PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)