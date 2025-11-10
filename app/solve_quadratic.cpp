// app/solve_quadratic.cpp
#include "solve_quadratic.h"
#include <cmath>
#include <sstream>
#include <iomanip>
#include <stdexcept>

std::string formatNumber(double x) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(6) << x;
    return out.str();
}

// Линейное уравнение
std::string solveLinear(double b, double c) {
    const double eps = 1e-12;
    if (std::abs(b) < eps && std::abs(c) < eps)
        return "Бесконечно много решений (тождество 0=0)\n";
    if (std::abs(b) < eps)
        return "Решений нет\n";

    double x = -c / b;
    std::ostringstream out;
    out << "Одно решение: x = " << formatNumber(x) << "\n";
    return out.str();
}

// Два действительных корня
std::string solveTwoRealRoots(double a, double b, double D) {
    double sqrtD = std::sqrt(D);
    double x1 = (-b - sqrtD) / (2 * a);
    double x2 = (-b + sqrtD) / (2 * a);
    std::ostringstream out;
    out << "Два действительных корня:\n";
    out << "x1 = " << formatNumber(x1) << "\n";
    out << "x2 = " << formatNumber(x2) << "\n";
    return out.str();
}

// Двойной или комплексные корни
std::string solveOtherRoots(double a, double b, double D) {
    const double eps = 1e-12;
    std::ostringstream out;
    if (std::abs(D) <= eps) {
        double x = -b / (2 * a);
        out << "Двойной корень: x = " << formatNumber(x) << "\n";
    } else {
        double real = -b / (2 * a);
        double imag = std::sqrt(-D) / (2 * std::abs(a));
        out << std::fixed << std::setprecision(12);
        out << "Комплексные корни:\n";
        out << "x1 = " << real << " + " << imag << "i\n";
        out << "x2 = " << real << " - " << imag << "i\n";
    }
    return out.str();
}

// Главная функция
std::string solveQuadratic(double a, double b, double c) {
    if (!std::isfinite(a) || !std::isfinite(b) || !std::isfinite(c))
        throw std::invalid_argument("Коэффициенты должны быть конечными числами");

    const double eps = 1e-12;
    if (std::abs(a) < eps)
        return solveLinear(b, c);

    double D = b * b - 4 * a * c;
    if (D > eps)
        return solveTwoRealRoots(a, b, D);
    return solveOtherRoots(a, b, D);
}
