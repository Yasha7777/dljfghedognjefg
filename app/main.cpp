// app/main.cpp
#include <bits/stdc++.h>
#include "solve_quadratic.h"
using namespace std;

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Решение ax² + bx + c = 0\n";

    double a, b, c;
    if (argc == 4) {
        try {
            a = stod(argv[1]);
            b = stod(argv[2]);
            c = stod(argv[3]);
        } catch (...) {
            cerr << "Ошибка: некорректные аргументы\n";
            return 1;
        }
    } else {
        cout << "Введите a b c: ";
        if (!(cin >> a >> b >> c)) {
            cerr << "Ошибка ввода\n";
            return 1;
        }
    }

    auto roots = solveQuadratic(a, b, c);

    if (roots.empty()) {
        cout << "Решений нет\n";
    } else if (roots.size() == 1) {
        cout << fixed << setprecision(6);
        cout << "Двойной корень: x = " << roots[0] << "\n";
    } else {
        cout << fixed << setprecision(6);
        cout << "Два действительных корня:\n";
        cout << "x1 = " << roots[0] << "\n";
        cout << "x2 = " << roots[1] << "\n";
    }

    return 0;
}
