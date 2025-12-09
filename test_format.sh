#!/bin/bash
# Test if clang-format is working properly

echo "=========================================="
echo "Clang-Format Configuration Test"
echo "=========================================="
echo

# Check if clang-format is installed
echo "1. Checking clang-format installation..."
if command -v clang-format &> /dev/null; then
    echo "   ✓ clang-format found at: $(which clang-format)"
    echo "   Version: $(clang-format --version)"
else
    echo "   ✗ clang-format not found!"
    exit 1
fi
echo

# Check if .clang-format exists
echo "2. Checking .clang-format configuration..."
if [ -f .clang-format ]; then
    echo "   ✓ .clang-format file exists"
else
    echo "   ✗ .clang-format file not found!"
    exit 1
fi
echo

# Create a test file
echo "3. Creating badly formatted test file..."
cat > /tmp/format_test.cpp << 'EOF'
#include <iostream>
int add(int a,int b){return a+b;}
int main(){
int x=5;int y=10;
std::cout<<"Result: "<<add(x,y)<<std::endl;
return 0;}
EOF
echo "   ✓ Test file created"
echo

# Show original
echo "4. Original (badly formatted) code:"
echo "-----------------------------------"
cat /tmp/format_test.cpp
echo "-----------------------------------"
echo

# Format it
echo "5. Formatted code:"
echo "-----------------------------------"
clang-format /tmp/format_test.cpp
echo "-----------------------------------"
echo

# Test on actual project file
echo "6. Testing on project files..."
for file in src/*.cpp include/*.h; do
    if [ -f "$file" ]; then
        echo "   Checking $file..."
        clang-format --dry-run --Werror "$file" 2>&1 && echo "   ✓ $file is properly formatted" || echo "   ⚠ $file needs formatting"
    fi
done
echo

echo "=========================================="
echo "Test complete!"
echo "=========================================="
echo
echo "VSCode Integration:"
echo "  1. Reload VSCode window (Cmd+Shift+P → 'Reload Window')"
echo "  2. Open a .cpp file"
echo "  3. Try manual format: Shift+Option+F (Mac) or Shift+Alt+F"
echo "  4. Make a change and save to test format-on-save"
echo
echo "If format-on-save still doesn't work, see FORMATTING.md"
