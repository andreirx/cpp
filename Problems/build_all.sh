#!/bin/bash
# Build all problems using the compiler settings from config.sh

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "$SCRIPT_DIR/config.sh"

echo "Using compiler: $CXX"
echo "Flags: $CXXFLAGS"
echo ""

TOTAL=0
SUCCESS=0
FAILED=0
FAILED_LIST=()

# Find all directories containing a Makefile
while IFS= read -r makefile; do
    dir=$(dirname "$makefile")
    problem_name=$(basename "$dir")
    TOTAL=$((TOTAL + 1))

    echo "Building: $problem_name"

    if (cd "$dir" && make clean >/dev/null 2>&1; make 2>&1); then
        SUCCESS=$((SUCCESS + 1))
        echo "  OK"
    else
        FAILED=$((FAILED + 1))
        FAILED_LIST+=("$problem_name")
        echo "  FAILED"
    fi
done < <(find "$SCRIPT_DIR" -name "Makefile" -type f | sort)

echo ""
echo "========================================="
echo "Results: $SUCCESS/$TOTAL succeeded"
if [ $FAILED -gt 0 ]; then
    echo "Failed builds:"
    for name in "${FAILED_LIST[@]}"; do
        echo "  - $name"
    done
    exit 1
fi
