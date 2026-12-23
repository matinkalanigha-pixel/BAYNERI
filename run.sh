#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${BUILD_DIR:-$ROOT_DIR/build}"
BUILD_TYPE="${CMAKE_BUILD_TYPE:-Release}"
BUILD_JOBS="${BUILD_JOBS:-2}"
MODE="run"
CLEAN_BUILD=0

usage() {
    cat <<'HELP'
Usage: ./run.sh [--rebuild | --test | --help]

Options:
  --rebuild  Clean and rebuild the project before launching it.
  --test     Build the project, run all available tests, and exit.
  --help     Show this help message.
HELP
}

for argument in "$@"; do
    case "$argument" in
        --rebuild) CLEAN_BUILD=1 ;;
        --test) MODE="test" ;;
        --help) usage; exit 0 ;;
        *) printf 'Unknown option: %s\n\n' "$argument" >&2; usage >&2; exit 2 ;;
    esac
done

if ! command -v cmake >/dev/null 2>&1; then
    printf '%s\n' 'Error: CMake was not found. Install cmake first.' >&2
    exit 1
fi

if ! command -v c++ >/dev/null 2>&1; then
    printf '%s\n' 'Error: A C++ compiler was not found.' >&2
    exit 1
fi

printf '%s\n' 'Configuring BAYNERI...'
cmake -S "$ROOT_DIR" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE="$BUILD_TYPE" -DBUILD_TESTING=ON

if [[ "$CLEAN_BUILD" -eq 1 ]]; then
    cmake --build "$BUILD_DIR" --clean-first --parallel "$BUILD_JOBS"
else
    cmake --build "$BUILD_DIR" --parallel "$BUILD_JOBS"
fi

printf '\n%s\n' 'Running all available tests...'
ctest --test-dir "$BUILD_DIR" --output-on-failure

if [[ "$MODE" == "test" ]]; then
    exit 0
fi

printf '\n%s\n' 'Starting BAYNERI...'
exec "$BUILD_DIR/BAYNERI"
