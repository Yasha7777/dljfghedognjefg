// app/main.cpp
#include <bits/stdc++.h>
#include "solve_quadratic.h"  // ← ВАЖНО: подключаем функцию
using namespace std;

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Решение ax^2 + bx + c = 0\n";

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

    try {
        string result = solveQuadratic(a, b, c);  // ← ВСЯ ЛОГИКА ЗДЕСЬ
        cout << result;
    } catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
