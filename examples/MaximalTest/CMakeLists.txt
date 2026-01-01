cmake_minimum_required(VERSION 3.12)
project(test C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

include_directories(${CMAKE_SOURCE_DIR}/../../)

add_executable(test
    test.c
)

if (MSVC)
    target_compile_options(test PRIVATE /W4)
else()
    target_compile_options(test PRIVATE -Wall -Wextra)
endif()
