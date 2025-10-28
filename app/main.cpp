#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Решение ax^2 + bx + c = 0\n";
    double a, b, c;
    if (argc == 4) {
        a = stod(argv[1]); b = stod(argv[2]); c = stod(argv[3]);
    } else {
        cout << "Введите a b c: ";
        if (!(cin >> a >> b >> c)) {
            cerr << "Ошибка ввода\n";
            return 1;
        }
    }

    const double eps = 1e-12;

    if (fabs(a) < eps) {
        // Линейное уравнение bx + c = 0
        if (fabs(b) < eps) {
            if (fabs(c) < eps) {
                cout << "Бесконечно много решений (тождество 0=0)\n";
            } else {
                cout << "Решений нет\n";
            }
        } else {
            double x = -c / b;
            cout.setf(std::ios::fixed); cout << setprecision(12);
            cout << "Одно решение: x = " << x << "\n";
        }
        return 0;
    }

    // Квадратное
    double D = b*b - 4*a*c;

    cout.setf(std::ios::fixed); cout << setprecision(12);
    if (D > eps) {
        double sqrtD = sqrt(D);
        // Численно устойчивое вычисление корней
        double q = -0.5 * (b + copysign(sqrtD, b));
        double x1 = q / a;
        double x2;
        if (fabs(q) > eps) x2 = c / q;
        else               x2 = (-b - sqrtD) / (2*a); // запасной вариант
        if (x1 > x2) swap(x1, x2);
        cout << "Два действительных корня:\n"
             << "x1 = " << x1 << "\n"
             << "x2 = " << x2 << "\n";
    } else if (fabs(D) <= eps) {
        double x = -b / (2*a);
        cout << "Двойной корень: x = " << x << "\n";
    } else {
        double sqrtAbs = sqrt(-D);
        double realPart = -b / (2*a);
        double imagPart = sqrtAbs / (2*fabs(a));
        cout << "Комплексные корни:\n";
        cout << "x1 = " << realPart << " + " << imagPart << "i\n";
        cout << "x2 = " << realPart << " - " << imagPart << "i\n";
    }
    return 0;
}

