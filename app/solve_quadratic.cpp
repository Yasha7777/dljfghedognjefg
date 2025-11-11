// solve_quadratic.cpp
#include "solve_quadratic.h"
#include <cmath>
#include <sstream>
#include <iomanip>
#include <algorithm>

std::string formatNumber(double x) {
    std::ostringstream out;
    if (std::abs(std::floor(x) - x) < 1e-12) {
        out << static_cast<long long>(x);
    } else {
        out << std::fixed << std::setprecision(6) << x;
    }
    return out.str();
}

// 1. Линейное: ax = 0 → bx + c = 0
std::string solveLinear(double b, double c) {
    const double eps = 1e-12;
    if (std::abs(b) < eps) {
        return std::abs(c) < eps ?
            "Бесконечно много решений (0=0)\n" :
            "Решений нет\n";
    }
    double x = -c / b;
    return "Одно решение: x = " + formatNumber(x) + "\n";
}

// 2. Два действительных корня — численно устойчивый метод
std::string solveTwoRealRoots(double a, double b, double c, double sqrtD) {
    double q = -0.5 * (b + std::copysign(sqrtD, b));
    double x1 = q / a;
    double x2 = c / q;  // используем c — точнее при малом q
    if (x1 > x2) std::swap(x1, x2);

    std::ostringstream out;
    out << "Два действительных корня:\n";
    out << "x1 = " << formatNumber(x1) << "\n";
    out << "x2 = " << formatNumber(x2) << "\n";
    return out.str();
}

// 3. Двойной корень
std::string solveDoubleRoot(double a, double b) {
    double x = -b / (2 * a);
    return "Двойной корень: x = " + formatNumber(x) + "\n";
}

// ГЛАВНАЯ: без комплексных — как будто их нет
std::string solveQuadratic(double a, double b, double c) {
    if (std::isnan(a) || std::isnan(b) || std::isnan(c)) {
        throw std::invalid_argument("NaN input");
    }

    const double eps = 1e-12;
    if (std::abs(a) < eps) {
        return solveLinear(b, c);
    }

    double D = b * b - 4 * a * c;

    if (D > eps) {
        double sqrtD = std::sqrt(D);
        return solveTwoRealRoots(a, b, c, sqrtD);  // c используется!
    }
    if (std::abs(D) <= eps) {
        return solveDoubleRoot(a, b);
    }
    // D < 0 → комплексные? НЕТ. В этом мире — их нет.
    return "Решений нет\n";
}
