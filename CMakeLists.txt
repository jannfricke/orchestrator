cmake_minimum_required(VERSION 3.29)
project(orchestrator LANGUAGES C VERSION 0.02)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE Debug)

set(SANITIZER_FLAGS "-fsanitize=address")
add_compile_options(${SANITIZER_FLAGS})
add_link_options(${SANITIZER_FLAGS})

add_library(orchestrator)

enable_testing()

add_subdirectory(src)
add_subdirectory(tests)
