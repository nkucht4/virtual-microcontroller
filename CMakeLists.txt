cmake_minimum_required(VERSION 3.20)
project(vmcu LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23) 
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}>")

include(dependencies.cmake)

add_subdirectory(src)

enable_testing()
add_subdirectory(tests)