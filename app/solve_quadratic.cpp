#include "solve_quadratic.h"
#include <cmath>
#include <sstream>
#include <iomanip>
#include <algorithm>

std::string formatNumber(double x) {
    std::ostringstream out;
    if (std::floor(x) == x) { // целое число
        out << static_cast<long long>(x);
    } else { // дробное число
        out << std::fixed << std::setprecision(6) << x;
    }
    return out.str();
}

std::string solveQuadratic(double a, double b, double c) {
    if (std::isnan(a) || std::isnan(b) || std::isnan(c)) {
        throw std::invalid_argument("Invalid input");
    }

    std::ostringstream out;

    // Линейное уравнение
    if (a == 0.0) {
        if (b == 0.0) {
            return "Решений нет\n";
        }
        double x = -c / b;
        out << "Одно решение: x = " << formatNumber(x) << "\n";
        return out.str();
    }

    double discriminant = b * b - 4 * a * c;

    // Два действительных корня
    if (discriminant > 0) {
        double sqrtD = std::sqrt(discriminant);
        double x1 = (-b - sqrtD) / (2 * a);
        double x2 = (-b + sqrtD) / (2 * a);
        if (x1 > x2) std::swap(x1, x2); // сортировка по возрастанию
        out << "Два действительных корня:\n";
        out << "x1 = " << formatNumber(x1) << "\n";
        out << "x2 = " << formatNumber(x2) << "\n";
        return out.str();
    }
    // Двойной корень
    else if (discriminant == 0) {
        double x = -b / (2 * a);
        out << "Двойной корень: x = " << formatNumber(x) << "\n";
        return out.str();
    }
    // Комплексные корни
    else {
        double realPart = -b / (2 * a);
        double imagPart = std::sqrt(-discriminant) / (2 * a);
        out << std::fixed << std::setprecision(12);
        // Исправляем -0.0 на 0.0
        if (std::abs(realPart) < 1e-12) realPart = 0.0;
        out << "Комплексные корни:\n";
        out << "x1 = " << realPart << " + " << imagPart << "i\n";
        out << "x2 = " << realPart << " - " << imagPart << "i\n";
        return out.str();
    }
}
