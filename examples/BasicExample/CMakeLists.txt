cmake_minimum_required(VERSION 3.12)
project(basic_example C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

include_directories(${CMAKE_SOURCE_DIR}/../../)

add_executable(basic_example
    basic_example.c
)

if (MSVC)
    target_compile_options(basic_example PRIVATE /W4)
else()
    target_compile_options(basic_example PRIVATE -Wall -Wextra)
endif()
