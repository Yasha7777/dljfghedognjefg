#include "solve_quadratic.h"
#include <cmath>
#include <vector>
#include <algorithm>

std::vector<double> solveQuadratic(double a, double b, double c) {
    std::vector<double> roots;

    // NaN → сразу пусто
    if (std::isnan(a) || std::isnan(b) || std::isnan(c)) {
        return roots;
    }

    const double eps = 1e-12;

    // a = 0, b = 0 → 0=0 или 0=c → нет решений или бесконечно → возвращаем пусто
    if (std::abs(a) < eps && std::abs(b) < eps) {
        return roots;  // покрыто: a=0, b=0, c=любой
    }

    // a = 0 → линейное: bx + c = 0
    if (std::abs(a) < eps) {
        roots.push_back(-c / b);
        return roots;  // покрыто: a=0, b≠0
    }

    double D = b * b - 4 * a * c;

    // D < 0 → нет вещественных корней (как будто их нет в этом мире)
    if (D < -eps) {
        return roots;  // покрыто: D < 0
    }

    // D ≈ 0 → один корень
    if (std::abs(D) < eps) {
        roots.push_back(-b / (2 * a));
        return roots;  // покрыто: D ≈ 0
    }

    // D > 0 → два корня (числовая устойчивость)
    double sqrtD = std::sqrt(D);
    double q = -0.5 * (b + std::copysign(sqrtD, b));
    double x1 = q / a;
    double x2 = c / q;

    roots.push_back(x1);
        roots.push_back(x2);
        std::sort(roots.begin(), roots.end());  // x1 ≤ x2

        return roots;
}
