cmake_minimum_required(VERSION 3.10)
project(googletest VERSION 1.14.0 LANGUAGES CXX)

# Устанавливаем стандарт C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Включаем флаги для покрытия кода (для CI)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --coverage")

# Определяем исходные файлы для gtest
set(GTEST_SOURCES
    src/gtest-all.cc
    src/gtest.cc
    src/gtest-death-test.cc
    src/gtest-filepath.cc
    src/gtest-matchers.cc
    src/gtest-port.cc
    src/gtest-printers.cc
    src/gtest-test-part.cc
    src/gtest-typed-test.cc
)

# Создаём библиотеку gtest
add_library(gtest STATIC ${GTEST_SOURCES})
target_include_directories(gtest PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(gtest PRIVATE Threads::Threads)

# Создаём библиотеку gtest_main
add_library(gtest_main STATIC src/gtest_main.cc)
target_link_libraries(gtest_main PUBLIC gtest)

# Находим потоки (необходимы для Google Test)
find_package(Threads REQUIRED)
