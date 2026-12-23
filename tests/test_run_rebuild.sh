#!/usr/bin/env bash
set -Eeuo pipefail

ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
TMP_ROOT="$(mktemp -d)"
trap 'rm -rf -- "$TMP_ROOT"' EXIT
PROJECT="$TMP_ROOT/project"
BIN="$TMP_ROOT/bin"
mkdir -p "$PROJECT" "$BIN" "$PROJECT/build"
cp "$ROOT_DIR/run.sh" "$PROJECT/run.sh"
touch "$PROJECT/CMakeLists.txt"
printf '%s\\n' 'stale cache from a different checkout' > "$PROJECT/build/CMakeCache.txt"

cat > "$BIN/cmake" <<'STUB'
#!/usr/bin/env bash
set -Eeuo pipefail
if [[ "${1:-}" == "-S" ]]; then
    BUILD=""
    while (($#)); do
        if [[ "$1" == "-B" ]]; then BUILD="$2"; shift 2; else shift; fi
    done
    [[ -n "$BUILD" ]]
    if [[ -e "$BUILD/CMakeCache.txt" ]]; then
        echo "stale CMakeCache still exists at configure time" >&2
        exit 91
    fi
    mkdir -p "$BUILD"
    : > "$BUILD/CMakeCache.txt"
    exit 0
fi
if [[ "${1:-}" == "--build" ]]; then
    exit 0
fi
echo "unexpected cmake invocation: $*" >&2
exit 92
STUB

cat > "$BIN/ctest" <<'STUB'
#!/usr/bin/env bash
exit 0
STUB
chmod +x "$BIN/cmake" "$BIN/ctest"

PATH="$BIN:$PATH" BUILD_DIR="$PROJECT/build" BUILD_JOBS=1 \
    bash "$PROJECT/run.sh" --rebuild --test >/dev/null

echo "Stale CMake cache is removed before configuration: OK"

# Ensure --rebuild refuses to delete paths outside the checkout.
OUTSIDE="$TMP_ROOT/outside-build"
mkdir -p "$OUTSIDE"
: > "$OUTSIDE/keep-me"
if PATH="$BIN:$PATH" BUILD_DIR="$OUTSIDE" BUILD_JOBS=1 \
    bash "$PROJECT/run.sh" --rebuild --test >/dev/null 2>&1; then
    echo "Expected external build directory to be rejected." >&2
    exit 1
fi
[[ -f "$OUTSIDE/keep-me" ]]
echo "External build directory is protected: OK"
