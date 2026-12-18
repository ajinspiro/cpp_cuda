cmake_minimum_required(VERSION 3.20)
project(bresenham_practice CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# The library containing YOUR implementation.
add_library(bresenham src/bresenham.cpp)
target_include_directories(bresenham PUBLIC include)

enable_testing()
add_subdirectory(tests)
