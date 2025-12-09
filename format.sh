#!/bin/bash
# Format all C++ source files in the project

echo "Formatting C++ files..."

# Find and format all .cpp and .h files, excluding build directory
find . -path ./build -prune -o \( -name "*.cpp" -o -name "*.h" \) -print0 | \
    xargs -0 clang-format -i

echo "✓ Formatting complete!"
