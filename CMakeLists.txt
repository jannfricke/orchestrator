cmake_minimum_required(VERSION 3.29)
project(orchestrator LANGUAGES C VERSION 0.01)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE Debug)

add_library(orchestrator)

enable_testing()

add_subdirectory(src)
add_subdirectory(include)
add_subdirectory(tests)
