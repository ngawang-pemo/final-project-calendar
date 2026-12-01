#!/bin/sh
# Usage: ./test.sh [image]   (default image: animal_year:1.0)
# Runs the container with several inputs and checks the output / exit code.

IMAGE="${1:-animal_year:1.0}"
FAILED=0

# check "<args>" "<expected output>"
check() {
  out=$(docker run --rm "$IMAGE" $1 2>/dev/null)
  if [ "$out" = "$2" ]; then
    echo "PASS: $1 -> $out"
  else
    echo "FAIL: $1 -> got '$out', expected '$2'"
    FAILED=1
  fi
}

# check_fails "<args>"   (the program must exit with an error)
check_fails() {
  if docker run --rm "$IMAGE" $1 >/dev/null 2>&1; then
    echo "FAIL: '$1' should have failed but succeeded"
    FAILED=1
  else
    echo "PASS: '$1' failed as expected"
  fi
}

# Run internal C unit tests inside the container
check "--test"       "All 9 C unit tests passed!"

# Valid CLI test cases (distinct from the C unit tests)
check "2026"         "Fire Male Horse Year"
check "2022 3 2"     "Iron Female Ox Year"
check "2022 3 3"     "Water Male Tiger Year"
check "2024 2 29"    "Wood Male Dragon Year"
check "1960 7 1"     "Iron Male Mouse Year"

# Invalid input test cases (must return non-zero exit code)
check_fails ""
check_fails "2026 2 30"
check_fails "2026 13 1"
check_fails "2026 2 18 99 100"
check_fails "abc"
check_fails "-5"
check_fails "2026x 2 3"

if [ "$FAILED" -eq 0 ]; then
  echo "All tests passed"
else
  echo "Some tests failed"
fi
exit $FAILED