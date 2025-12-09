cmake_minimum_required(VERSION 3.20)
project(MyApp VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable testing
enable_testing()
include(FetchContent)

# Export compile commands for tools (clang-tidy, IDEs)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Debug/Release flags
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message(STATUS "Debug build")
    add_compile_options(-g -O0)  # Debug symbols, no optimization
else()
    message(STATUS "Release build")
    add_compile_options(-O3)      # Maximum optimization
endif()

# Source files
set(SOURCES
    src/math_utils.cpp
    src/memory_demo.cpp
    src/thread_demo.cpp
)

# Create a library from math_utils so both app and tests can use it
add_library(math_utils_lib ${SOURCES})
target_include_directories(math_utils_lib PUBLIC ${CMAKE_SOURCE_DIR}/include)

# Link threading library
find_package(Threads REQUIRED)
target_link_libraries(math_utils_lib PUBLIC Threads::Threads)

# Executable (main app)
add_executable(myapp src/main.cpp)
target_link_libraries(myapp PRIVATE math_utils_lib)

# ============================================
# Google Test Setup
# ============================================
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# ============================================
# Tests
# ============================================
# Test executable
add_executable(tests
    tests/test_math_utils.cpp
    tests/test_memory.cpp
    tests/test_threads.cpp
)

target_link_libraries(tests
    PRIVATE
    math_utils_lib
    GTest::gtest_main
)

# Discover tests
include(GoogleTest)
gtest_discover_tests(tests)
