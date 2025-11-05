// app/solve_quadratic.cpp
#include "solve_quadratic.h"
#include <cmath>
#include <sstream>
#include <iomanip>
#include <algorithm>

std::string formatNumber(double x) {
    std::ostringstream out;
    // Целое число — без .000000
    if (std::abs(std::floor(x) - x) < 1e-12) {
        out << static_cast<long long>(x);
    } else {
        out << std::fixed << std::setprecision(6) << x;
    }
    return out.str();
}

std::string solveQuadratic(double a, double b, double c) {
    if (std::isnan(a) || std::isnan(b) || std::isnan(c)) {
        throw std::invalid_argument("Invalid input");
    }

    std::ostringstream out;
    const double eps = 1e-12;

    // Линейное уравнение: bx + c = 0
    if (std::abs(a) < eps) {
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

    // Квадратное уравнение
    double D = b * b - 4 * a * c;

    if (D > eps) {
        // Два действительных корня (численно устойчиво)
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

    if (std::abs(D) <= eps) {
        // Двойной корень
        double x = -b / (2 * a);
        out << "Двойной корень: x = " << formatNumber(x) << "\n";
        return out.str();
    }

    // Комплексные корни
    double realPart = -b / (2 * a);
    double imagPart = std::sqrt(-D) / (2 * std::abs(a));
    out << std::fixed << std::setprecision(12);
    if (std::abs(realPart) < eps) realPart = 0.0;

    out << "Комплексные корни:\n";
    out << "x1 = " << realPart << " + " << imagPart << "i\n";
    out << "x2 = " << realPart << " - " << imagPart << "i\n";
    return out.str();
}
