#pragma once

#include <gtest/gtest.h>
#include <stdexcept>
#include <cmath>
#include <string>
#include <iostream>
#include "../app/solve_quadratic.h"

inline const double EPS = 1e-6;

struct TestCase {
    double a, b, c;
    std::string expected;
    bool expectThrow;
};

TEST(QuadraticTests, AllCases) {
    std::vector<TestCase> cases = {
        {1, -3, 2, "Два действительных корня:\nx1 = 1\nx2 = 2\n", false},
        {1, -2, 1, "Двойной корень: x = 1\n", false},
        {0, 3, -2, "Одно решение: x = 0.666667\n", false},
        {NAN, 1, 2, "", true},
        {1, NAN, 2, "", true},
        {1, 2, NAN, "", true},
        {1, 1, -2, "Два действительных корня:\nx1 = -2\nx2 = 1\n", false},
        {100, -200, 100, "Двойной корень: x = 1\n", false},
        {0.0001, -0.0002, 0.0001, "Двойной корень: x = 1\n", false},
        {1, -2, 0, "Два действительных корня:\nx1 = 0\nx2 = 2\n", false},
        {2, 0, 2, "Комплексные корни:\nx1 = 0.000000000000 + 1.000000000000i\nx2 = 0.000000000000 - 1.000000000000i\n", false}, // Исправлен
        {1, 2, 2, "Комплексные корни:\nx1 = -1.000000000000 + 1.000000000000i\nx2 = -1.000000000000 - 1.000000000000i\n", false} // Новый
    };

    int testNumber = 0;
    for (const auto& tc : cases) {
        testNumber++;
        std::cout << "Тест номер " << testNumber << "\n";
        std::cout << "Входные данные: a=" << tc.a << ", b=" << tc.b << ", c=" << tc.c << "\n";
        
        if (tc.expectThrow) {
            std::cout << "Ожидалось: исключение std::invalid_argument\n";
            bool threw = false;
            try {
                solveQuadratic(tc.a, tc.b, tc.c);
            } catch (const std::invalid_argument&) {
                threw = true;
            }
            std::cout << "Итог: " << (threw ? "Все ок" : "Не все ок") << "\n";
            std::cout << "------------------------\n";
            EXPECT_THROW(solveQuadratic(tc.a, tc.b, tc.c), std::invalid_argument)
                << "Failed on a=" << tc.a << " b=" << tc.b << " c=" << tc.c;
        } else {
            std::cout << "Ожидалось:\n" << tc.expected;
            std::string result = solveQuadratic(tc.a, tc.b, tc.c);
            bool testPassed = (result == tc.expected);
            std::cout << "Итог: " << (testPassed ? "Все ок" : "Не все ок") << "\n";
            std::cout << "------------------------\n";
            EXPECT_EQ(result, tc.expected) << "Failed on a=" << tc.a << " b=" << tc.b << " c=" << tc.c;
        }
    }
}
