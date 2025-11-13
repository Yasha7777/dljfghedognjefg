#include <gtest/gtest.h>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "../app/solve_quadratic.h"

const double EPS = 1e-9;

struct FileTestCase {
    double a, b, c;
    std::vector<double> expected_roots;
    bool no_solution = false;
};

// Вспомогательная функция: сравнение векторов
bool vectors_eq(const std::vector<double>& a, const std::vector<double>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (std::abs(a[i] - b[i]) > EPS) return false;
    }
    return true;
}

TEST(QuadraticFileTests, FileInput) {
    std::ifstream fin(TESTS_DIR "/input/test_cases_new.txt");
    ASSERT_TRUE(fin.is_open()) << "Не найден файл test_cases_new.txt";

    std::string line;
    int test_num = 0;

    while (std::getline(fin, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        FileTestCase tc;
        std::string marker;

        if (!(iss >> tc.a >> tc.b >> tc.c)) continue;

        // Формат файла:
        // 1 -3 2    → два корня: 1 2
        // 1 0 1     → no_solution
        // 0 2 -4    → one: 2

        std::getline(std::fin, line);
        std::istringstream next_line(line);

        if (next_line >> marker && marker == "no_solution") {
            tc.no_solution = true;
        } else {
            double root;
            while (next_line >> root) {
                tc.expected_roots.push_back(root);
            }
        }

        test_num++;
        std::cout << "Тест " << test_num << ": a=" << tc.a << " b=" << tc.b << " c=" << tc.c << "\n";

        auto result = solveQuadratic(tc.a, tc.b, tc.c);

        if (tc.no_solution) {
            EXPECT_TRUE(result.empty()) << "Ожидалось: нет решений";
        } else {
            ASSERT_TRUE(vectors_eq(result, tc.expected_roots))
                << "Ожидалось: " << tc.expected_roots.size() << " корней";
        }
        std::cout << "ОК\n------------------------\n";
    }
}
