#!/bin/bash
echo "Building all .c files using gcc"
echo "Target: Strict C17"

# Ensure the BINARY output directory exists
mkdir -p ../BINARY/BCG

# Loop through every .c file in the current directory
for f in *.c; do
    # We don't want to compile compat.c into its own standalone executable
    if [ "$f" != "compat.c" ]; then
        echo "Compiling $f..."
        
        # Compiler Flags Explained:
        # -std=c17 : Enforce strict C17 standard compliance
        # -Wall    : Enable all standard warnings
        # -Wextra  : Enable extra warnings to catch more potential bugs
        # -o       : Set output executable path
        
        gcc -std=c17 -Wall -Wextra "$f" compat.c -o "../BINARY/BCG/${f%.c}"
        
        if [ $? -ne 0 ]; then
            echo "[!] Failed to compile $f"
        else
            echo "[OK] Compiled $f"
        fi
    fi
done

echo "Build process completed."
