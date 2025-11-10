// app/solve_quadratic.cpp
#include "solve_quadratic.h"
#include <cmath>
#include <sstream>
#include <iomanip>
#include <algorithm>

if (!std::isfinite(a) || !std::isfinite(b) || !std::isfinite(c)) {
    throw std::invalid_argument("Коэффициенты должны быть конечными числами");
}

std::string formatNumber(double x) {
    std::ostringstream out;
    if (std::abs(std::floor(x) - x) < 1e-12) {
        out << static_cast<long long>(x);
    } else {
        out << std::fixed << std::setprecision(6) << x;
    }
    return out.str();
}

// 1. Линейное уравнение
std::string solveLinear(double b, double c) {
    std::ostringstream out;
    const double eps = 1e-12;

    if (std::abs(b) < eps) {
        if (std::abs(c) < eps) {
            return "Бесконечно много решений (тождество 0=0)\n";
        } else {
            return "Решений нет\n";
        }
    }
    double x = -c / b;
    out << "Одно решение: x = " << formatNumber(x) << "\n";
    return out.str();
}

// 2. Два действительных корня — ДОБАВЬ c
std::string solveTwoRealRoots(double a, double b, double c, double D) {
    std::ostringstream out;
    const double eps = 1e-12;
    double sqrtD = std::sqrt(D);
    double q = -0.5 * (b + std::copysign(sqrtD, b));
    double x1 = q / a;
    double x2 = (std::abs(q) > eps) ? c / q : (-b - sqrtD) / (2 * a);
    if (x1 > x2) std::swap(x1, x2);

    out << "Два действительных корня:\n";
    out << "x1 = " << formatNumber(x1) << "\n";
    out << "x2 = " << formatNumber(x2) << "\n";
    return out.str();
}

// 3. Двойной или комплексные корни
std::string solveOtherRoots(double a, double b, double D) {
    std::ostringstream out;
    const double eps = 1e-12;

    if (std::abs(D) <= eps) {
        double x = -b / (2 * a);
        out << "Двойной корень: x = " << formatNumber(x) << "\n";
        return out.str();
    }

    double realPart = -b / (2 * a);
    double imagPart = std::sqrt(-D) / (2 * std::abs(a));
    out << std::fixed << std::setprecision(12);
    if (std::abs(realPart) < eps) realPart = 0.0;

    out << "Комплексные корни:\n";
    out << "x1 = " << realPart << " + " << imagPart << "i\n";
    out << "x2 = " << realPart << " - " << imagPart << "i\n";
    return out.str();
}

// ГЛАВНАЯ ФУНКЦИЯ
std::string solveQuadratic(double a, double b, double c) {
    if (std::isnan(a) || std::isnan(b) || std::isnan(c)) {
        throw std::invalid_argument("Invalid input");
    }

    const double eps = 1e-12;
    if (std::abs(a) < eps) {
        return solveLinear(b, c);
    }

    double D = b * b - 4 * a * c;
    if (D > eps) {
        return solveTwoRealRoots(a, b, c, D);  // ← ПЕРЕДАЁМ c
    }
    return solveOtherRoots(a, b, D);
}
