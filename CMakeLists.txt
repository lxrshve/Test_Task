cmake_minimum_required(VERSION 3.20)

project(
    test_task
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
include_directories(lib)

add_subdirectory(bin)

enable_testing()
add_subdirectory(tests)
