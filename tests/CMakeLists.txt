cmake_minimum_required(VERSION 3.10)
project(tests)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

# Подключаем GTest
find_package(GTest REQUIRED)

# Добавляем include-путь к app/, чтобы найти solve_quadratic.h и т.п.
include_directories(${CMAKE_SOURCE_DIR}/app)

# Определяем макрос с путём к тестам (для доступа к файлам данных в тестах)
add_definitions(-DTESTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

# Заголовки (если используются)
set(TEST_HEADERS test_quadratic.h)

# --- Сборка теста ---
add_executable(quadratic_file_test quadratic_file_test.cpp ${TEST_HEADERS})

target_link_libraries(quadratic_file_test
    PRIVATE
        quad_lib          # ваша библиотека — уже проинструментирована в app/CMakeLists.txt
        GTest::gtest
        GTest::gtest_main
        pthread
)

# ❗ НЕ вызываем setup_coverage — покрытие берётся из quad_lib автоматически
# ❗ НЕ линкуем gcov явно — --coverage (в quad_lib) тянет libgcov при линковке

add_test(NAME quadratic_file_test COMMAND quadratic_file_test)
