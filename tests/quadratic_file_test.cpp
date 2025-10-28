#include <gtest/gtest.h>
#include <fstream>
#include <string>
#include <iostream>
#include "test_quadratic.h"
#include "../app/solve_quadratic.h"

TEST(QuadraticFileTests, FileInput) {
    std::ifstream fin(TESTS_DIR "/input/test_cases.txt");
    ASSERT_TRUE(fin.is_open()) << "Не удалось открыть файл с тестами";

    TestCase tc;
    std::string line;
    int testNumber = 0;

    while (fin >> tc.a >> tc.b >> tc.c) {
        testNumber++;
        std::getline(fin, line); // Пропускаем остаток строки после чисел
        std::ostringstream expected;
        while (std::getline(fin, line)) {
            if (line.empty()) break;
            expected << line << "\n";
        }
        tc.expected = expected.str();

        std::cout << "Тест номер " << testNumber << "\n";
        std::cout << "Входные данные: a=" << tc.a << ", b=" << tc.b << ", c=" << tc.c << "\n";
        std::cout << "Ожидалось:\n" << tc.expected;
        
        std::string result = solveQuadratic(tc.a, tc.b, tc.c);
        bool testPassed = (result == tc.expected);
        std::cout << "Итог: " << (testPassed ? "Все ок" : "Не все ок") << "\n";
        std::cout << "------------------------\n";

        EXPECT_EQ(result, tc.expected) << "Failed on a=" << tc.a << " b=" << tc.b << " c=" << tc.c;
    }

    fin.close();
}
