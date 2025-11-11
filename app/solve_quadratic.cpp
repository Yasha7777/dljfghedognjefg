// app/solve_quadratic.cpp
#include "solve_quadratic.h"
#include <cmath>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>

static std::string formatNumber(double x) {
    const double eps = 1e-12;
    if (std::fabs(x) < eps) x = 0.0; // убираем -0.000000
    std::ostringstream out;
    if (std::fabs(std::floor(x) - x) < eps) {
        // если число целое (в пределах eps)
        out << static_cast<long long>(std::llround(x));
    } else {
        // если нецелое, выводим до 6 знаков
        out << std::fixed << std::setprecision(6) << x;
    }
    return out.str();
}

// 1. Линейное уравнение
static std::string solveLinear(double b, double c) {
    const double eps = 1e-12;
    if (std::fabs(b) < eps) {
        if (std::fabs(c) < eps)
            return "Бесконечно много решений (тождество 0=0)\n";
        else
            return "Решений нет\n";
    }
    double x = -c / b;
    std::ostringstream out;
    out << "Одно решение: x = " << formatNumber(x) << "\n";
    return out.str();
}

// 2. Два действительных корня — УСТОЙЧИВЫЙ МЕТОД
static std::string solveTwoRealRoots(double a, double b, double c, double D) {
    const double eps = 1e-12;
    double sqrtD = std::sqrt(D);  // ✅ только ОДНО объявление

    double x1, x2;

    // Защита от потери точности при вычитании близких чисел
    if (b >= 0) {
        x1 = (-b - sqrtD) / (2 * a);
        // Избегаем деления на маленькое число: если знаменатель ≈ 0 — используем альтернативу
        double denom = -b - sqrtD;
        if (std::fabs(denom) < eps) {
            x2 = (-b + sqrtD) / (2 * a);
        } else {
            x2 = (2 * c) / denom;
        }
    } else { // b < 0
        x1 = (2 * c) / (-b + sqrtD);
        double denom = -b + sqrtD;
        if (std::fabs(denom) < eps) {
            x1 = (-b - sqrtD) / (2 * a);
        }
        x2 = (-b + sqrtD) / (2 * a);
    }

    if (x1 > x2) std::swap(x1, x2);  // ✅ только ОДИН swap

    std::ostringstream out;
    out << "Два действительных корня:\n";
    out << "x1 = " << formatNumber(x1) << "\n";
    out << "x2 = " << formatNumber(x2) << "\n";
    return out.str();
}

// 3. Двойной или комплексные корни
static std::string solveOtherRoots(double a, double b, double D) {
    const double eps = 1e-12;
    std::ostringstream out;

    if (std::fabs(D) <= eps) {
        double x = -b / (2 * a);
        out << "Двойной корень: x = " << formatNumber(x) << "\n";
        return out.str();
    }

    // Комплексные корни: D < 0
    double realPart = -b / (2 * a);
    double imagPart = std::sqrt(-D) / (2 * std::fabs(a));  // ✅ std::sqrt(-D), не sqrtD
    if (std::fabs(realPart) < eps) realPart = 0.0;

    out << std::fixed << std::setprecision(12);
    out << "Комплексные корни:\n";
    out << "x1 = " << realPart << " + " << imagPart << "i\n";
    out << "x2 = " << realPart << " - " << imagPart << "i\n";
    return out.str();
}

// Главная функция
std::string solveQuadratic(double a, double b, double c) {
    if (!std::isfinite(a) || !std::isfinite(b) || !std::isfinite(c))
        throw std::invalid_argument("Коэффициенты должны быть конечными числами");

    const double eps = 1e-12;
    if (std::fabs(a) < eps)
        return solveLinear(b, c);

    double D = b * b - 4 * a * c;
    if (D > eps)
        return solveTwoRealRoots(a, b, c, D);
    return solveOtherRoots(a, b, D);
}
