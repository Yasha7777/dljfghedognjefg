cat > README.md << 'EOF'
# lw_1_software_testing

Лабораторная работа №5: Статический анализ кода (CppCheck, Clang-Tidy, SonarQube) + покрытие тестами.

## Бейджи

![Quality Gate](https://sqube.cs.petrsu.ru/api/project_badges/measure?project=kachalin_lw_1_software_testing_f007080a-7774-44fb-b215-3f1eea9e9a59&metric=alert_status&token=sqa_66f8c82647a8108585244649892661d1def7bc65)
![Coverage](https://sqube.cs.petrsu.ru/api/project_badges/measure?project=kachalin_lw_1_software_testing_f007080a-7774-44fb-b215-3f1eea9e9a59&metric=coverage&token=sqa_66f8c82647a8108585244649892661d1def7bc65)
![Pipeline](https://gitlab.cs.petrsu.ru/kachalin/lw_1_software_testing/badges/main/pipeline.svg)
![Coverage Badge](https://gitlab.cs.petrsu.ru/kachalin/lw_1_software_testing/badges/main/coverage.svg)

## Отчёты

- [SonarQube Dashboard](https://sqube.cs.petrsu.ru/dashboard?id=kachalin_lw_1_software_testing_f007080a-7774-44fb-b215-3f1eea9e9a59)
- [Coverage Report (HTML)](https://kachalin.gitlab.cs.petrsu.ru/lw_1_software_testing/-/pages)

## Описание

Решение квадратного уравнения `ax² + bx + c = 0`.

- `app/` — исходный код
- `tests/` — тесты
- `build/` — сборка
- `.gitlab-ci.yml` — CI/CD: build → test → analysis → pages

## Сборка и запуск

```bash
mkdir -p build && cd build
cmake ..
make
./solve_quadratic_test  # тесты
