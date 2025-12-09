# Modern C++ Project

A well-organized modern C++ console application with unit testing and formatting.

## Project Structure

```
cplusplus/
├── CMakeLists.txt          # Build configuration
├── .clang-format           # Code formatting rules
├── format.sh               # Auto-format script
├── include/                # Public headers
│   └── math_utils.h
├── src/                    # Source files
│   ├── main.cpp
│   └── math_utils.cpp
├── tests/                  # Unit tests
│   └── test_math_utils.cpp
└── build/                  # Build output (gitignored)
```

## Requirements

- **CMake** 3.20+
- **C++ Compiler** with C++20 support (Clang/GCC)
- **clang-format** (for code formatting)

## Building

```bash
# Configure
cmake -B build -DCMAKE_BUILD_TYPE=Debug

# Build
cmake --build build

# Run
./build/myapp
```

## Testing

```bash
# Run tests directly
./build/tests

# Or using CTest
cd build && ctest --output-on-failure
```

## Code Formatting

### Auto-format all files
```bash
./format.sh
```

### Format specific file
```bash
clang-format -i src/main.cpp
```

### Check formatting without modifying
```bash
clang-format --dry-run src/main.cpp
```

## VSCode Integration

With the `.vscode/settings.json` configured:
- Files auto-format on save
- Uses project's `.clang-format` style
- Build tasks available (Cmd+Shift+B)

## C++ Standard

This project uses **C++20** features:
- Modern standard library
- Auto type deduction
- Range-based for loops
- Smart pointers ready

## Adding New Modules

1. Create header in `include/your_module.h`
2. Create implementation in `src/your_module.cpp`
3. Add to `CMakeLists.txt` SOURCES
4. Create tests in `tests/test_your_module.cpp`

## Code Style

- **Style Guide**: Google C++ Style (with modifications)
- **Indent**: 4 spaces
- **Line Length**: 100 characters
- **Pointers**: `int* ptr` (left-aligned)
