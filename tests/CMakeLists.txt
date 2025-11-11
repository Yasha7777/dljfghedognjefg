cmake_minimum_required(VERSION 3.10)
project(tests)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

# Подключаем GTest правильно
find_package(GTest REQUIRED)

include_directories(${CMAKE_SOURCE_DIR}/app)

function(setup_coverage target_name)
    target_compile_options(${target_name} PRIVATE --coverage -g -O0)
    target_link_options(${target_name} PRIVATE --coverage)
endfunction()

add_definitions(-DTESTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

set(TEST_HEADERS test_quadratic.h)

# --- quadratic_file_test ---
add_executable(quadratic_file_test quadratic_file_test.cpp ${TEST_HEADERS})
target_link_libraries(quadratic_file_test 
    PRIVATE 
        quad_lib 
        GTest::gtest 
        GTest::gtest_main 
        pthread
        gcov
)
setup_coverage(quadratic_file_test)
add_test(NAME quadratic_file_test COMMAND quadratic_file_test)
