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
    local forbidden="${4:-}"
    local output

    if ! output=$("$BIN" < "$fixture"); then
        echo "FAIL: $name (non-zero exit code)"
        failures=$((failures + 1))
        return
    fi

    if ! printf '%s\n' "$output" | grep -Fq "$expected"; then
        echo "FAIL: $name (expected '$expected')"
        failures=$((failures + 1))
        return
    fi

    if [ -n "$forbidden" ] && printf '%s\n' "$output" | grep -Fq "$forbidden"; then
        echo "FAIL: $name (unexpected '$forbidden')"
        failures=$((failures + 1))
        return
    fi

    echo "PASS: $name"
}

run_case "red_win_1"     "red_win_1.in"     "Player Red wins! Game over"
run_case "red_win_2"     "red_win_2.in"     "Player Red wins! Game over"
run_case "red_win_3"     "red_win_3.in"     "Player Red wins! Game over"
run_case "blue_win"      "blue_win.in"      "Player Blue wins! Game over"
run_case "resign_blue"   "resign.in"        "Player Blue resigned. Player Red wins!"
run_case "resign_red"    "resign_red.in"    "Player Red resigned. Player Blue wins!"
run_case "invalid_input" "invalid_input.in" "Player Blue resigned. Player Red wins!"
run_case "cross_link"    "cross_link.in"    "Pin F5 auto-linked to pin D6" "Pin C5 auto-linked to pin E6"
run_case "cross_link_ls" "cross_link.in"    "F5-D6"
run_case "cmd_empty"     "commands.in"      "No active links yet."
run_case "cmd_red_link"  "commands.in"      "E1-F3"
run_case "cmd_blue_link" "commands.in"      "A2-C3"
run_case "cmd_quit"      "commands.in"      "Game ended."
run_case "eof"           "eof.in"           "Input ended. Exiting game."   "resigned"

if [ "$failures" -ne 0 ]; then
    echo "$failures test(s) failed." >&2
    exit 1
fi

echo "All tests passed."
