#ifndef MEMORY_DEMO_H
#define MEMORY_DEMO_H

#include <iostream>
#include <memory>
#include <string>
#include <vector>

// ============================================
// RAII Example: File Handler
// ============================================
class FileHandler {
   private:
    std::string filename;
    bool isOpen;

   public:
    explicit FileHandler(const std::string& name);
    ~FileHandler();

    // Delete copy constructor and assignment (we own a resource)
    FileHandler(const FileHandler&) = delete;
    FileHandler& operator=(const FileHandler&) = delete;

    // Allow move semantics
    FileHandler(FileHandler&& other) noexcept;
    FileHandler& operator=(FileHandler&& other) noexcept;

    void write(const std::string& data);
    bool isFileOpen() const {
        return isOpen;
    }
};

// ============================================
// Example Class for Smart Pointers
// ============================================
class Person {
   private:
    std::string name;
    int age;

   public:
    Person(std::string n, int a);
    ~Person();

    std::string getName() const {
        return name;
    }
    int getAge() const {
        return age;
    }
    void celebrate();
};

// ============================================
// Smart Pointer Demonstrations
// ============================================
namespace MemoryDemo {
// 1. unique_ptr - Exclusive ownership
void demonstrateUniquePtr();

// 2. shared_ptr - Shared ownership
void demonstrateSharedPtr();

// 3. weak_ptr - Non-owning reference
void demonstrateWeakPtr();

// 4. RAII pattern
void demonstrateRAII();

// 5. Memory leaks (what NOT to do)
void showMemoryLeaks();

// Run all demonstrations
void runAll();
}  // namespace MemoryDemo

#endif  // MEMORY_DEMO_H
