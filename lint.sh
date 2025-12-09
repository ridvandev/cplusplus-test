#!/bin/bash
# Run clang-tidy on all source files

LLVM_PATH="/opt/homebrew/opt/llvm/bin"
CLANG_TIDY="$LLVM_PATH/clang-tidy"

if [ ! -f "$CLANG_TIDY" ]; then
    echo "Error: clang-tidy not found at $CLANG_TIDY"
    echo "Install with: brew install llvm"
    exit 1
fi

echo "Running clang-tidy on project files..."
echo "=========================================="

# Check if we have compile_commands.json
if [ ! -f "build/compile_commands.json" ]; then
    echo "Build directory not properly configured."
    echo "Running: cmake -B build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON"
    cmake -B build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
    echo ""
fi

# Run clang-tidy on source files
for file in src/*.cpp; do
    if [ -f "$file" ]; then
        echo ""
        echo "Checking: $file"
        echo "---"
        $CLANG_TIDY -p build "$file" 2>&1 | grep -v "^Suppressed" | head -50
    fi
done

echo ""
echo "=========================================="
echo "Tip: Fix suggestions with --fix flag:"
echo "  $CLANG_TIDY -p build --fix src/main.cpp"
