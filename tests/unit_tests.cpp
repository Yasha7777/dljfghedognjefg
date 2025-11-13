// tests/unit_tests.cpp
#include <gtest/gtest.h>
#include <cmath>
#include "../app/solve_quadratic.h"

const double EPS = 1e-9;

TEST(QuadraticSolver, TwoRoots) {
    auto r = solveQuadratic(1, -3, 2);
    ASSERT_EQ(r.size(), 2);
    EXPECT_NEAR(r[0], 1.0, EPS);   // ← теперь правильно: меньший корень первый
    EXPECT_NEAR(r[1], 2.0, EPS);   // ← больший второй
}

TEST(QuadraticSolver, DoubleRoot) {
    auto r = solveQuadratic(1, 2, 1);
    ASSERT_EQ(r.size(), 1);
    EXPECT_NEAR(r[0], -1.0, EPS);
}

TEST(QuadraticSolver, NoRealRoots) {
    EXPECT_TRUE(solveQuadratic(1, 0, 1).empty());
}

TEST(QuadraticSolver, Linear) {
    auto r = solveQuadratic(0, 2, -4);
    ASSERT_EQ(r.size(), 1);
    EXPECT_NEAR(r[0], 2.0, EPS);
}

TEST(QuadraticSolver, Degenerate) {
    EXPECT_TRUE(solveQuadratic(0, 0, 0).empty());
    EXPECT_TRUE(solveQuadratic(0, 0, 5).empty());
}

TEST(QuadraticSolver, NaN_InputA) {
    EXPECT_TRUE(solveQuadratic(NAN, 1.0, 2.0).empty());
}

TEST(QuadraticSolver, NaN_InputB) {
    EXPECT_TRUE(solveQuadratic(1.0, NAN, 2.0).empty());
}

TEST(QuadraticSolver, NaN_InputC) {
    EXPECT_TRUE(solveQuadratic(1.0, 2.0, NAN).empty());
}
