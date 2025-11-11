#!/bin/bash
set -e

CPP_SRC_FILES=$(find ./app -name "*.cpp" -o -name "*.h")

echo "Found files: $CPP_SRC_FILES"
if [ -n "$CPP_SRC_FILES" ]; then
  # Сохраняем полный вывод в файл clang-tidy.txt
  clang-tidy --quiet \
    --header-filter='.*app/.*' \
    $CPP_SRC_FILES -- \
    -x c++ \
    -std=c++17 \
    -I./app > clang-tidy.txt 2>&1

  echo "clang-tidy finished. Results saved to clang-tidy.txt"
else
  echo "No source files found." > clang-tidy.txt
fi
