cmake_minimum_required(VERSION 3.7)
project(quad)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_definitions ("-Wall -Wextra -Wpedantic -Weffc++ -Wconversion -Wunreachable-code -Wold-style-cast")

set(SOURCES
        main.cpp
        )

add_library(quad_lib solve_quadratic.cpp)
add_executable(quad main.cpp)
target_link_libraries(quad quad_lib)
