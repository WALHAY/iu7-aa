#!/bin/bash

UNIT_OUT=$(./out/unit-testing)

echo "$UNIT_OUT"

SUM_TESTS=$(echo "$UNIT_OUT" | grep -o "Checks: [0-9]*" | grep -o "[0-9]*")
FAILURES=$(echo "$UNIT_OUT" | grep -o "Failures: [0-9]*" | grep -o "[0-9]*")
ERRORS=$(echo "$UNIT_OUT" | grep -o "Errors: [0-9]*" | grep -o "[0-9]*")

FAILED=$((FAILURES + ERRORS))
PASSED=$((SUM_TESTS - FAILED))

COVERAGE="$(gcov out/mx.o -n | grep -o ":.*\." | grep -o "[0-9]*")"

DTST=$(date +"%Y-%m-%dT%H:%M:%S%:z")

mkdir -p ready

jq -n --arg timestamp "$DTST" \
	--arg coverage "$COVERAGE" \
	--arg passed "$PASSED" \
	--arg failed "$FAILED" \
	'{
    timestamp: $timestamp,
    coverage: $coverage,
    passed: $passed,
    failed: $failed,
  }' >unit-report.json
