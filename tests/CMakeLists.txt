cmake_minimum_required(VERSION 3.10)
project(tests)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

include_directories(${CMAKE_SOURCE_DIR}/app)
include_directories(${GTEST_INCLUDE_DIRS})

add_definitions(-DTESTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

set(TEST_HEADERS test_quadratic.h)

# Основные тесты
add_executable(runTests main.cpp ${TEST_HEADERS})
target_link_libraries(runTests 
    gtest 
    gtest_main 
    pthread 
    quad_lib
    # Для покрытия
    gcov
)
add_test(NAME runTests COMMAND runTests)

# Файловые тесты
add_executable(quadratic_file_test quadratic_file_test.cpp ${TEST_HEADERS})
target_link_libraries(quadratic_file_test 
    gtest 
    gtest_main 
    pthread 
    quad_lib
    gcov
)
add_test(NAME quadratic_file_test COMMAND quadratic_file_test)

# Выходные тесты
add_executable(quadratic_output_tests quadratic_output_tests.cpp ../app/solve_quadratic.cpp)
target_link_libraries(quadratic_output_tests 
    gtest 
    gtest_main 
    pthread 
    quad_lib
    gcov
)
add_test(NAME quadratic_output_tests COMMAND quadratic_output_tests)
