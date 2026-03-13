#!/bin/bash
# One-time migration script: converts all Makefiles to use ?= for CXX and CXXFLAGS
# This allows environment variables to override the defaults

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

COUNT=0

while IFS= read -r makefile; do
    # Replace 'CXX = ' with 'CXX ?= ' (only at line start)
    # Replace 'CXXFLAGS = ' with 'CXXFLAGS ?= ' (only at line start)
    if grep -q '^CXX = \|^CXXFLAGS = ' "$makefile"; then
        sed -i '' \
            -e 's/^CXX = /CXX ?= /' \
            -e 's/^CXXFLAGS = /CXXFLAGS ?= /' \
            "$makefile"
        COUNT=$((COUNT + 1))
        echo "Updated: $makefile"
    fi
done < <(find "$SCRIPT_DIR" -name "Makefile" -type f)

echo ""
echo "Migration complete. Updated $COUNT Makefiles."
