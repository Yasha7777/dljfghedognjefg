cmake_minimum_required(VERSION 3.10)
project(tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()
find_package(GTest REQUIRED)

include_directories(${CMAKE_SOURCE_DIR}/app)
add_definitions(-DTESTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

function(setup_coverage target)
    target_compile_options(${target} PRIVATE -g -O0 --coverage)
    target_link_options(${target} PRIVATE --coverage)
endfunction()

# === Юнит-тесты ===
add_executable(unit_tests unit_tests.cpp)
target_link_libraries(unit_tests PRIVATE quad_lib GTest::gtest GTest::gtest_main pthread)
setup_coverage(unit_tests)
add_test(NAME UnitTests COMMAND unit_tests)

# === Файловый тест ===
add_executable(quadratic_file_test quadratic_file_test.cpp)
target_link_libraries(quadratic_file_test PRIVATE quad_lib GTest::gtest GTest::gtest_main pthread)
setup_coverage(quadratic_file_test)
add_test(NAME FileTests COMMAND quadratic_file_test)
