#!/bin/bash
# Runs every test case on one executable and compares it with the expected output.
# Usage: ./run_tests.sh ./hk_monitor
# Do not modify this file.

EXE="$1"
if [ -z "$EXE" ] || [ ! -x "$EXE" ]; then
	echo "Usage: $0 <executable>"
	exit 1
fi

rm -rf test_out	# start clean, so no result is left over from an earlier run
mkdir -p test_out
pass=0
fail=0

run_case() {
	local name="$1"; shift
	"$EXE" "$@" > "test_out/$name.out" 2>&1
	echo "exit=$?" >> "test_out/$name.out"
	if diff -q "expected/$name.out" "test_out/$name.out" > /dev/null; then
		echo "PASS  $name"
		pass=$((pass + 1))
	else
		echo "FAIL  $name   (compare: diff expected/$name.out test_out/$name.out)"
		fail=$((fail + 1))
	fi
}

check_csv() {
	local name="$1"
	if diff -q "expected/$name.csv" "test_out/$name.csv" > /dev/null 2>&1; then
		echo "PASS  $name.csv"
		pass=$((pass + 1))
	else
		echo "FAIL  $name.csv   (compare: diff expected/$name.csv test_out/$name.csv)"
		fail=$((fail + 1))
	fi
}

run_case nominal nominal.txt limits.txt test_out/nominal.csv
check_csv nominal
run_case stale   stale.txt   limits.txt test_out/stale.csv
check_csv stale
run_case burst   burst.txt   limits.txt test_out/burst.csv
run_case corrupt corrupt.txt limits.txt test_out/corrupt.csv
run_case badpath nominal.txt limits.txt /no_such_folder/out.csv

echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
