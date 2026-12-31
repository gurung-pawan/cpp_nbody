#!/bin/bash
# Usage: ./build.sh [debug|release|profile]   (default: release)
set -euo pipefail

cd "$(dirname "$0")"
preset="${1:-release}"

cmake --preset "$preset"
cmake --build --preset "$preset"

# Point clangd at the preset that was built last
ln -sf "$preset/compile_commands.json" build/compile_commands.json
