#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
BIN="$ROOT_DIR/twixt"

if [ ! -x "$BIN" ]; then
    echo "Error: $BIN not found or not executable. Run 'make' first." >&2
    exit 1
fi

failures=0

run_case() {
    local name="$1"
    local fixture="$ROOT_DIR/tests/fixtures/$2"
    local expected="$3"
    local output

    if ! output=$("$BIN" < "$fixture"); then
        echo "FAIL: $name (non-zero exit code)"
        failures=$((failures + 1))
        return
    fi

    if printf '%s\n' "$output" | grep -Fq "$expected"; then
        echo "PASS: $name"
    else
        echo "FAIL: $name (expected '$expected')"
        failures=$((failures + 1))
    fi
}

run_case "red_win_1" "red_win_1.in" "Player Red wins! Game over"
run_case "red_win_2" "red_win_2.in" "Player Red wins! Game over"
run_case "red_win_3" "red_win_3.in" "Player Red wins! Game over"
run_case "blue_win"  "blue_win.in"  "Player Blue wins! Game over"
run_case "resign"    "resign.in"    "Player Red resigned. Player Blue wins!"

if [ "$failures" -ne 0 ]; then
    echo "$failures test(s) failed." >&2
    exit 1
fi

echo "All tests passed."
