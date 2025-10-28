cmake_minimum_required(VERSION 3.10)
project(quad)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_definitions("-Wall -Wextra -Wpedantic -Weffc++ -Wconversion -Wunreachable-code -Wold-style-cast")

# Библиотека с основной логикой
add_library(quad_lib solve_quadratic.cpp)

# Основное приложение
add_executable(quad main.cpp)
target_link_libraries(quad quad_lib)

# === ПОКРЫТИЕ: флаги для генерации .gcno/.gcda ===
target_compile_options(quad_lib PRIVATE --coverage)
target_link_options(quad_lib PRIVATE --coverage)

target_compile_options(quad PRIVATE --coverage)
target_link_options(quad PRIVATE --coverage)
