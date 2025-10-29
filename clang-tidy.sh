#!/bin/bash
set -e

CPP_SRC_FILES=$(find ./app -name "*.cpp" -o -name "*.h")

echo "Found files: $CPP_SRC_FILES"
if [ -n "$CPP_SRC_FILES" ]; then
  clang-tidy --quiet \
    --header-filter='.*app/.*' \
    $CPP_SRC_FILES -- \
    -x c++ \
    -std=c++17 \
    -I./app
fi
