cmake_minimum_required(VERSION 3.10)
project(quad)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_definitions("-Wall -Wextra -Wpedantic -Weffc++ -Wconversion -Wunreachable-code -Wold-style-cast")

# Библиотека с основной логикой
add_library(quad_lib solve_quadratic.cpp)

# Флаги покрытия
target_compile_options(quad_lib PRIVATE --coverage)
target_link_libraries(quad_lib PUBLIC --coverage)  # <-- PUBLIC, чтобы исполняемые файлы получили линковку

# Основное приложение
add_executable(quad main.cpp)
target_link_libraries(quad
    PRIVATE quad_lib
)
