// tests/runTests.cpp
#include <gtest/gtest.h>
#include "../app/solve_quadratic.h"

TEST(QuadraticUnit, LinearOneRoot) {
    EXPECT_EQ(solveQuadratic(0, 3, -6), "Одно решение: x = 2\n");
}

TEST(QuadraticUnit, LinearNoSolution) {
    EXPECT_EQ(solveQuadratic(0, 0, 5), "Решений нет\n");
}

TEST(QuadraticUnit, LinearInfinite) {
    EXPECT_EQ(solveQuadratic(0, 0, 0), "Бесконечно много решений (тождество 0=0)\n");
}

TEST(QuadraticUnit, TwoRealRoots) {
    std::string res = solveQuadratic(1, -5, 6);
    EXPECT_TRUE(res.find("Два действительных корня") != std::string::npos);
    EXPECT_TRUE(res.find("x1 = 2") != std::string::npos);
    EXPECT_TRUE(res.find("x2 = 3") != std::string::npos);
}

TEST(QuadraticUnit, DoubleRoot) {
    EXPECT_EQ(solveQuadratic(1, -2, 1), "Двойной корень: x = 1\n");
}

TEST(QuadraticUnit, ComplexRoots) {
    std::string res = solveQuadratic(1, 0, 1);
    EXPECT_TRUE(res.find("Комплексные корни") != std::string::npos);
    EXPECT_TRUE(res.find("+ 1i") != std::string::npos || res.find("+ 1.000000i") != std::string::npos);
}

TEST(QuadraticUnit, InvalidInput) {
    EXPECT_THROW(solveQuadratic(NAN, 1, 1), std::invalid_argument);
}

TEST(QuadraticUnit, NumericalStability) {  // q-метод
    std::string res = solveQuadratic(1, -1e8, 1);
    EXPECT_TRUE(res.find("x1 = 0") != std::string::npos);
    EXPECT_TRUE(res.find("x2 = 100000000") != std::string::npos);
}
