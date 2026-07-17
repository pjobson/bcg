#!/bin/bash
echo "Building BCG games with GCC for Linux..."

SRC_DIR="SOURCE/BCG"
BIN_DIR="bin"
COMPAT_SRC="$SRC_DIR/compat.c"

mkdir -p "$BIN_DIR"

SUCCESS=0
FAILED=0

for src in "$SRC_DIR"/*.c; do
    name=$(basename "$src" .c)

    # Skip compat.c - it's a library, not a standalone game
    if [ "$name" = "compat" ]; then
        continue
    fi

    echo "Compiling $name..."
    if gcc -std=c17 -Wall -o "$BIN_DIR/$name" "$src" "$COMPAT_SRC" -lm 2>&1; then
        ((SUCCESS++))
    else
        echo "FAILED: $name"
        ((FAILED++))
    fi
done

echo ""
echo "Build complete: $SUCCESS succeeded, $FAILED failed"
