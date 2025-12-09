#include <iostream>
#include <string>
#include <vector>

#include "math_utils.h"
#include "memory_demo.h"
#include "thread_demo.h"

int main(int argc, char* argv[]) {
    std::cout << "=== Modern C++ Learning Project ===" << '\n';

    // Basic variables
    int x = 10;
    int y = 20;
    int result = add(x, y);

    std::cout << x << " + " << y << " = " << result << '\n';

    // Working with vectors
    std::vector<int> numbers = {5, 10, 15, 20, 25};
    double avg{calculateAverage(numbers)};

    std::cout << "Average: " << avg << '\n';
    // Command line arguments
    std::cout << "\nCommand line arguments:" << '\n';
    std::vector<std::string> args(argv, argv + argc);
    for (int i = 0; i < static_cast<int>(args.size()); ++i) {
        std::cout << "  argv[" << i << "] = " << args[i] << '\n';
    }

    // Memory management demonstrations
    if (argc > 1 && args[1] == "memory") {
        MemoryDemo::runAll();
    }

    // Threading demonstrations
    if (argc > 1 && args[1] == "threads") {
        ThreadDemo::runAll();
    }

    return 0;
}
