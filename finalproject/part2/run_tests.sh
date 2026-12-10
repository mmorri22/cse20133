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

run_case nominal  nominal.txt  limits.txt test_out/nominal.csv  1250000
check_csv nominal
run_case sequence sequence.txt limits.txt test_out/sequence.csv 2200000
check_csv sequence
run_case burst    burst.txt    limits.txt test_out/burst.csv    3075000
run_case corrupt  corrupt.txt  limits.txt test_out/corrupt.csv  4200000
run_case badpath  nominal.txt  limits.txt /no_such_folder/out.csv 1250000
run_case wrap     wrap.txt     limits.txt test_out/wrap.csv     4295092296
check_csv wrap
run_case age      age.txt      limits.txt test_out/age.csv      8825000
run_case future   nominal.txt  limits.txt test_out/future.csv   1165000
run_case tear     tear.txt     limits.txt test_out/tear.csv     4294967295 tear
run_case badclock nominal.txt  limits.txt test_out/badclock.csv 1250000 broken

echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
