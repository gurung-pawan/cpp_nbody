#!/usr/bin/env bash

set -euo pipefail
cd "$(dirname "$0")"

DIRS=(include src) # Add "tests" here later

find "${DIRS[@]}" -type f \( -name "*.h" -o -name "*.hpp" -o -name "*.c" -o -name "*.cpp" \) -exec clang-format -i --style=file {} +
