#!/usr/bin/env bash
#
# End-to-end tests for myPreCompiler.
#
# Every directory in tests/cases/ is a test case containing:
#   *.c                   the input file (exactly one; headers live next to it)
#   expected_stdout       the processed source code
#   expected_stderr       the statistics printed by -v, or the error message
#   expected_exit_code    optional, defaults to 0
#
# Usage:
#   tests/run_tests.sh <binary>            run all tests
#   tests/run_tests.sh --update <binary>   regenerate the expected_* files
#
# Set VALGRIND=1 to run every invocation under Valgrind (fails on leaks).

set -u
shopt -s nullglob

UPDATE=0
if [[ "${1:-}" == "--update" ]]; then
    UPDATE=1
    shift
fi

if [[ $# -ne 1 || ! -x "$1" ]]; then
    echo "usage: $0 [--update] <path-to-myPreCompiler>" >&2
    exit 2
fi

BINARY="$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"
TESTS_DIR="$(cd "$(dirname "$0")" && pwd)"
SCRATCH="$(mktemp -d)"
trap 'rm -rf "$SCRATCH"' EXIT

if [[ -t 1 ]]; then
    GREEN=$'\e[32m'; RED=$'\e[31m'; BOLD=$'\e[1m'; RESET=$'\e[0m'
else
    GREEN=""; RED=""; BOLD=""; RESET=""
fi

passed=0
failed=0

pass() { printf '  %sPASS%s  %s\n' "$GREEN" "$RESET" "$1"; passed=$((passed + 1)); }
fail() { printf '  %sFAIL%s  %s\n' "$RED" "$RESET" "$1"; failed=$((failed + 1)); }

# Runs the binary (optionally under Valgrind). Sets $exit_code.
run_binary() {
    if [[ "${VALGRIND:-0}" == "1" ]]; then
        valgrind --quiet --leak-check=full --show-leak-kinds=all \
            --errors-for-leak-kinds=all --error-exitcode=99 \
            --log-file="$SCRATCH/valgrind.log" "$BINARY" "$@"
    else
        "$BINARY" "$@"
    fi
    exit_code=$?
    if [[ "${VALGRIND:-0}" == "1" && $exit_code -eq 99 ]]; then
        cat "$SCRATCH/valgrind.log" >&2
    fi
}

# ---------------------------------------------------------------------------
# Golden-file tests
# ---------------------------------------------------------------------------
echo "${BOLD}Golden-file tests${RESET}"

for case_dir in "$TESTS_DIR"/cases/*/; do
    name="$(basename "$case_dir")"
    inputs=("$case_dir"*.c)
    if [[ ${#inputs[@]} -ne 1 ]]; then
        fail "$name (expected exactly one .c file)"
        continue
    fi
    input="$(basename "${inputs[0]}")"

    # Run from inside the case directory so that paths in the output are stable.
    pushd "$case_dir" > /dev/null
    run_binary -v "$input" > "$SCRATCH/stdout" 2> "$SCRATCH/stderr"
    popd > /dev/null

    if [[ $UPDATE -eq 1 ]]; then
        cp "$SCRATCH/stdout" "$case_dir/expected_stdout"
        cp "$SCRATCH/stderr" "$case_dir/expected_stderr"
        if [[ $exit_code -ne 0 ]]; then
            echo "$exit_code" > "$case_dir/expected_exit_code"
        else
            rm -f "$case_dir/expected_exit_code"
        fi
        echo "  updated $name"
        continue
    fi

    expected_code=0
    [[ -f "$case_dir/expected_exit_code" ]] && expected_code="$(cat "$case_dir/expected_exit_code")"

    if [[ $exit_code -ne $expected_code ]]; then
        fail "$name (exit code $exit_code, expected $expected_code)"
    elif ! diff -u "$case_dir/expected_stdout" "$SCRATCH/stdout" > "$SCRATCH/diff"; then
        fail "$name (stdout differs)"; cat "$SCRATCH/diff"
    elif ! diff -u "$case_dir/expected_stderr" "$SCRATCH/stderr" > "$SCRATCH/diff"; then
        fail "$name (stderr differs)"; cat "$SCRATCH/diff"
    else
        pass "$name"
    fi
done

[[ $UPDATE -eq 1 ]] && exit 0

# ---------------------------------------------------------------------------
# Command-line interface tests
# ---------------------------------------------------------------------------
echo "${BOLD}Command-line tests${RESET}"

# expect_exit <description> <expected exit code> <args...>
expect_exit() {
    local description="$1" expected="$2"
    shift 2
    run_binary "$@" > /dev/null 2>&1
    if [[ $exit_code -eq $expected ]]; then
        pass "$description"
    else
        fail "$description (exit code $exit_code, expected $expected)"
    fi
}

SAMPLE_DIR="$TESTS_DIR/cases/instructor_1"
cd "$SAMPLE_DIR" || exit 1

expect_exit "--help exits with 0"               0 --help
expect_exit "missing input file is an error"    1
expect_exit "unknown option is an error"        1 --unknown test1.c
expect_exit "-i without a value is an error"    1 -i
expect_exit "two input files is an error"       1 test1.c test1.c
expect_exit "nonexistent input file is an error" 1 does_not_exist.c
expect_exit "unwritable output is an error"     1 -i test1.c -o /nonexistent/dir/out.c

# Every way of choosing input and output must produce the same code.
run_binary test1.c > "$SCRATCH/reference"
for form in "-i test1.c -o OUT" "--in test1.c --out OUT" \
            "--in=test1.c --out=OUT" "-v -o OUT test1.c"; do
    rm -f "$SCRATCH/out"
    # shellcheck disable=SC2086  # word splitting of the command line is intended
    run_binary ${form//OUT/$SCRATCH/out} 2> /dev/null
    if [[ $exit_code -eq 0 ]] && cmp -s "$SCRATCH/reference" "$SCRATCH/out"; then
        pass "output file matches stdout ($form)"
    else
        fail "output file matches stdout ($form)"
    fi
done

# Statistics go to stderr, so stdout can be redirected on its own.
run_binary -v test1.c > "$SCRATCH/stdout" 2> /dev/null
if cmp -s "$SCRATCH/reference" "$SCRATCH/stdout"; then
    pass "-v keeps statistics out of stdout"
else
    fail "-v keeps statistics out of stdout"
fi

# ---------------------------------------------------------------------------
echo
total=$((passed + failed))
if [[ $failed -eq 0 ]]; then
    echo "${GREEN}${BOLD}All $total tests passed.${RESET}"
else
    echo "${RED}${BOLD}$failed of $total tests failed.${RESET}"
    exit 1
fi
