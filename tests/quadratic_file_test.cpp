#include <gtest/gtest.h>
#include <fstream>
#include <string>
#include <iostream>
#include <limits>         // ← ДОБАВЬ ЭТО
#include <stdexcept>      // ← Для std::invalid_argument
#include "test_quadratic.h"
#include "../app/solve_quadratic.h"

TEST(QuadraticFileTests, FileInput) {
    std::ifstream fin(TESTS_DIR "/input/test_cases.txt");
    ASSERT_TRUE(fin.is_open()) << "Не удалось открыть файл с тестами: " 
                                << TESTS_DIR "/input/test_cases.txt";

    TestCase tc;
    std::string line;
    int testNumber = 0;

    while (fin >> tc.a >> tc.b >> tc.c) {
        testNumber++;

        // ✅ НАДЁЖНО пропускаем остаток строки (включая \n)
        fin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        // Читаем ожидаемый вывод до пустой строки (или EOF)
        std::ostringstream expected;
        while (std::getline(fin, line) && !line.empty()) {
            expected << line << "\n";
        }
        tc.expected = expected.str();

        // Выводим информацию (опционально — можно убрать в CI)
        std::cout << "Тест номер " << testNumber << "\n";
        std::cout << "Входные данные: a=" << tc.a << ", b=" << tc.b << ", c=" << tc.c << "\n";
        std::cout << "Ожидалось:\n" << (tc.expected.empty() ? "[пусто]\n" : tc.expected);
       
        std::string result = solveQuadratic(tc.a, tc.b, tc.c);
        bool testPassed = (result == tc.expected);
        std::cout << "Итог: " << (testPassed ? "Все ок" : "Не все ок") << "\n";
        std::cout << "------------------------\n";

        EXPECT_EQ(result, tc.expected) 
            << "Failed on test #" << testNumber 
            << ": a=" << tc.a << ", b=" << tc.b << ", c=" << tc.c;
    }

    // Проверяем, что файл прочитан полностью (опционально)
    if (fin.eof()) {
        std::cout << "Все тесты из файла загружены. Всего: " << testNumber << "\n";
    } else {
        ADD_FAILURE() << "Ошибка чтения test_cases.txt: неожиданный конец или повреждение формата";
    }

    fin.close();
}

TEST(QuadraticFileTests, InvalidInput) {
    double nan = std::numeric_limits<double>::quiet_NaN();
    double inf = std::numeric_limits<double>::infinity();
    double ninf = -std::numeric_limits<double>::infinity();

    // NaN
    EXPECT_THROW(solveQuadratic(nan, 1, 1), std::invalid_argument);
    EXPECT_THROW(solveQuadratic(1, nan, 1), std::invalid_argument);
    EXPECT_THROW(solveQuadratic(1, 1, nan), std::invalid_argument);

    // Inf (после фикса кода — кидает)
    EXPECT_THROW(solveQuadratic(inf, 1, 1), std::invalid_argument);
    EXPECT_THROW(solveQuadratic(1, inf, 1), std::invalid_argument);
    EXPECT_THROW(solveQuadratic(1, 1, inf), std::invalid_argument);
    EXPECT_THROW(solveQuadratic(ninf, 1, 1), std::invalid_argument);
    EXPECT_THROW(solveQuadratic(1, ninf, 1), std::invalid_argument);
    EXPECT_THROW(solveQuadratic(1, 1, ninf), std::invalid_argument);
}

