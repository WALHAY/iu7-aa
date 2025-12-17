#!/bin/bash

FAILED="$(jq '.failed' check-report.json)"
PASSED="$(jq '.passed' check-report.json)"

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
