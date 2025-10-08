#!/usr/bin/env bash

step="${1:-0}"
exec="${2:-./main}"

testfile=$(find tests -name "step${step}*")

if [[ ! -f $testfile ]]; then
    echo "Test file not found for step${step}"
    exit 1
fi

echo "Running tests from: $testfile"

prev_line=""
test_num=1
pass_count=0
fail_count=0

while IFS= read -r line; do
    [[ "${line:0:2}" == ";;" ]] && continue
    [[ -z "$line" ]] && continue

    if [[ "$line" == ";=>"* ]]; then
        expected="${line#;=>}"
        output=$(echo "$prev_line" | $exec |  sed 's/^.*> //')
        if [[ "$output" == "$expected" ]]; then
            echo "√ Test $test_num passed"
            ((pass_count++))
        else
            echo "X Test $test_num failed"
            echo "   Input:    $prev_line"
            echo "   Expected: $expected"
            echo "   Got:      $output"
            ((fail_count++))
        fi

        ((test_num++))
    else
        prev_line="$line"
    fi
done < "$testfile"

echo
echo "Tests complete. Passed: $pass_count, Failed: $fail_count"
