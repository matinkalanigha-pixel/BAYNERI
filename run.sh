#!/usr/bin/env bash

set -euo pipefail

cd "$(dirname "$0")"

APP="./BAYNERI"
BUILD_STAMP=".BAYNERI-source-checksum"
CXX="${CXX:-g++}"
FORCE_BUILD=0

case "${1:-}" in
    "") ;;
    --rebuild) FORCE_BUILD=1 ;;
    *)
        printf '%s\n' "Usage: ./run.sh [--rebuild]"
        exit 2
        ;;
esac

SOURCE_CHECKSUM="$(cksum < main.cpp)"

if [[ "$FORCE_BUILD" -eq 0 && -x "$APP" && -f "$BUILD_STAMP" \
    && "$(<"$BUILD_STAMP")" == "$SOURCE_CHECKSUM" ]]; then
    printf '%s\n' "Using existing build."
    printf '%s\n' "Starting BAYNERI..."
    exec "$APP"
fi

if ! command -v "$CXX" >/dev/null 2>&1; then
    printf '%s\n' "Error: A C++ compiler was not found."
    exit 1
fi

if ! command -v pkg-config >/dev/null 2>&1; then
    printf '%s\n' "Error: pkg-config is not installed."
    exit 1
fi

if ! pkg-config --exists Qt6Widgets; then
    printf '%s\n' "Error: Qt 6 Widgets development files were not found."
    printf '%s\n' "Ubuntu/Debian: sudo apt install g++ pkg-config qt6-base-dev"
    exit 1
fi

read -r -a QT_CFLAGS <<< "$(pkg-config --cflags Qt6Widgets)"
read -r -a QT_LIBS <<< "$(pkg-config --libs Qt6Widgets)"

printf '%s\n' "Building BAYNERI..."
TEMP_APP="BAYNERI.tmp.$$"
trap 'rm -f "$TEMP_APP"' EXIT

"$CXX" main.cpp -o "$TEMP_APP" \
    -std=c++17 -O2 "${QT_CFLAGS[@]}" "${QT_LIBS[@]}"

mv -f "$TEMP_APP" "$APP"
printf '%s\n' "$SOURCE_CHECKSUM" > "$BUILD_STAMP"
trap - EXIT

printf '%s\n' "Build completed."
printf '%s\n' "Starting BAYNERI..."
exec "$APP"
