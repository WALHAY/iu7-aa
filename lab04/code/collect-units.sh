#!/bin/bash

BUILD="build"

./$BUILD/lab04_tests --gtest_output=json

REPORT="test_detail.json"

FAILED="$(jq '.failures' $REPORT)"
PASSED="$(jq '.tests' $REPORT)"

COVERAGE="$(gcovr --json-summary | jq '.line_percent')"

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
