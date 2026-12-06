#!/bin/sh
# Usage: sh test-web.sh
# The server must already be running:  python3 server.py
# Asks the website questions with curl and checks the replies.

URL="http://localhost:8000"
FAILED=0

# check "<name>" "<address>" "<text that must appear in the reply>"
check() {
  reply=$(curl -s "$URL$2")
  if echo "$reply" | grep -qF -- "$3"; then
    echo "PASS: $1"
  else
    echo "FAIL: $1 -> got '$reply', expected it to contain '$3'"
    FAILED=1
  fi
}

# Page
check "home page loads"            "/"                                     "Bhutanese Year Calculator"

# valid calculations
check "year only (2026)"           "/calculate?year=2026"                  "Fire Male Horse Year"
check "reference year 1984"        "/calculate?year=1984"                  "Wood Male Mouse Year"
check "day before Losar 2026"       "/calculate?year=2026&month=2&day=17"   "Wood Female Snake Year"
check "day of Losar 2026"           "/calculate?year=2026&month=2&day=18"   "Fire Male Horse Year"
check "leap day 2024"              "/calculate?year=2024&month=2&day=29"   "Wood Male Dragon Year"

# invalid input must be rejected
check "abc is rejected"               "/calculate?year=abc"                 "\"ok\": false"
check "empty year is rejected"         "/calculate?year="                    "\"ok\": false"
check "30 Feb is rejected"            "/calculate?year=2026&month=2&day=30" "\"ok\": false"
check "month without day is rejected"   "/calculate?year=2026&month=5"        "\"ok\": false"
check "--test as year is rejected"    "/calculate?year=--test"              "\"ok\": false"

if [ "$FAILED" -eq 0 ]; then
  echo "All website tests passed"
else
  echo "Some website tests failed"
fi
exit $FAILED