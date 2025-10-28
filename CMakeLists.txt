cmake_minimum_required(VERSION 3.10)
project(lw_1_software_testing)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

# Пробуем найти GTest или подмодуль
find_package(GTest)
if(NOT GTest_FOUND AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/googletest")
    add_subdirectory(googletest)
    set(GTest_FOUND TRUE)
endif()

add_subdirectory(app)
add_subdirectory(tests)
