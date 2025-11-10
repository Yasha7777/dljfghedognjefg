cmake_minimum_required(VERSION 3.10)
project(tests)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

include_directories(${CMAKE_SOURCE_DIR}/app)

function(setup_coverage target_name)
    target_compile_options(${target_name} PRIVATE --coverage)
    target_link_options(${target_name} PRIVATE --coverage)
endfunction()

add_definitions(-DTESTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

set(TEST_HEADERS test_quadratic.h)

# --- runTests (с main.cpp) ---
add_executable(runTests main.cpp runTests.cpp ${TEST_HEADERS})  # ← ДОБАВЬ runTests.cpp
target_link_libraries(runTests gtest gtest_main pthread quad_lib gcov)
setup_coverage(runTests)
add_test(NAME runTests COMMAND runTests)

# --- quadratic_file_test ---
add_executable(quadratic_file_test quadratic_file_test.cpp ${TEST_HEADERS})
target_link_libraries(quadratic_file_test gtest gtest_main pthread quad_lib gcov)
setup_coverage(quadratic_file_test)
add_test(NAME quadratic_file_test COMMAND quadratic_file_test)

# --- quadratic_output_tests ---
add_executable(quadratic_output_tests quadratic_output_tests.cpp ${TEST_HEADERS})
target_link_libraries(quadratic_output_tests gtest gtest_main pthread quad_lib gcov)
setup_coverage(quadratic_output_tests)
add_test(NAME quadratic_output_tests COMMAND quadratic_output_tests)
