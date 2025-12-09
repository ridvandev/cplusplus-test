#include "memory_demo.h"

#include <iostream>

// ============================================
// FileHandler Implementation (RAII)
// ============================================
FileHandler::FileHandler(const std::string& name) : filename(name), isOpen(true) {
    std::cout << "  [RAII] Opening file: " << filename << '\n';
    // In real code, open the file here
}

FileHandler::~FileHandler() {
    if (isOpen) {
        std::cout << "  [RAII] Closing file: " << filename << '\n';
        // In real code, close the file here
    }
}

FileHandler::FileHandler(FileHandler&& other) noexcept
    : filename(std::move(other.filename)), isOpen(other.isOpen) {
    other.isOpen = false;  // Transfer ownership
}

FileHandler& FileHandler::operator=(FileHandler&& other) noexcept {
    if (this != &other) {
        filename = std::move(other.filename);
        isOpen = other.isOpen;
        other.isOpen = false;
    }
    return *this;
}

void FileHandler::write(const std::string& data) {
    if (isOpen) {
        std::cout << "  [RAII] Writing to " << filename << ": " << data << '\n';
    }
}

// ============================================
// Person Implementation
// ============================================
Person::Person(std::string n, int a) : name(std::move(n)), age(a) {
    std::cout << "  [Object] Creating Person: " << name << " (age " << age << ")\n";
}

Person::~Person() {
    std::cout << "  [Object] Destroying Person: " << name << '\n';
}

void Person::celebrate() {
    age++;
    std::cout << "  [Object] " << name << " is now " << age << " years old!\n";
}

// ============================================
// Smart Pointer Demonstrations
// ============================================

void MemoryDemo::demonstrateUniquePtr() {
    std::cout << "\n=== unique_ptr Demo ===\n";
    std::cout << "unique_ptr = Exclusive ownership (only ONE owner)\n\n";

    {
        // Create a unique_ptr
        std::unique_ptr<Person> alice = std::make_unique<Person>("Alice", 25);
        alice->celebrate();

        // Cannot copy unique_ptr (compilation error if uncommented)
        // std::unique_ptr<Person> aliceCopy = alice;  // ERROR!

        // But can MOVE ownership
        std::unique_ptr<Person> aliceMoved = std::move(alice);
        // Now alice is nullptr, aliceMoved owns the Person

        if (alice == nullptr) {
            std::cout << "  alice is now nullptr (ownership transferred)\n";
        }

        aliceMoved->celebrate();

    }  // Person is automatically destroyed here when unique_ptr goes out of scope

    std::cout << "  Scope ended - Person automatically cleaned up!\n";
}

void MemoryDemo::demonstrateSharedPtr() {
    std::cout << "\n=== shared_ptr Demo ===\n";
    std::cout << "shared_ptr = Shared ownership (multiple owners, reference counted)\n\n";

    {
        // Create a shared_ptr
        std::shared_ptr<Person> bob = std::make_shared<Person>("Bob", 30);
        std::cout << "  Reference count: " << bob.use_count() << '\n';

        {
            // Create another shared_ptr pointing to the same Person
            std::shared_ptr<Person> bobAlias = bob;
            std::cout << "  Reference count: " << bob.use_count() << '\n';

            bobAlias->celebrate();

            // Both point to the same Person
            std::cout << "  bob age: " << bob->getAge() << '\n';
            std::cout << "  bobAlias age: " << bobAlias->getAge() << '\n';

        }  // bobAlias destroyed, but Person still alive

        std::cout << "  Inner scope ended\n";
        std::cout << "  Reference count: " << bob.use_count() << '\n';

    }  // bob destroyed, Person finally destroyed (count reaches 0)

    std::cout << "  Outer scope ended - Person cleaned up!\n";
}

void MemoryDemo::demonstrateWeakPtr() {
    std::cout << "\n=== weak_ptr Demo ===\n";
    std::cout << "weak_ptr = Non-owning reference (doesn't affect reference count)\n\n";

    std::weak_ptr<Person> weakCarol;

    {
        std::shared_ptr<Person> carol = std::make_shared<Person>("Carol", 28);
        weakCarol = carol;  // weak_ptr doesn't increase reference count

        std::cout << "  Reference count: " << carol.use_count() << '\n';
        std::cout << "  weak_ptr expired: " << (weakCarol.expired() ? "yes" : "no") << '\n';

        // To use weak_ptr, convert to shared_ptr
        if (auto lockedCarol = weakCarol.lock()) {
            lockedCarol->celebrate();
        }

    }  // carol destroyed

    std::cout << "  Scope ended\n";
    std::cout << "  weak_ptr expired: " << (weakCarol.expired() ? "yes" : "no") << '\n';
}

void MemoryDemo::demonstrateRAII() {
    std::cout << "\n=== RAII Demo ===\n";
    std::cout << "RAII = Resource Acquisition Is Initialization\n";
    std::cout << "Resources are acquired in constructor, released in destructor\n\n";

    {
        FileHandler file("data.txt");
        file.write("Hello, RAII!");
        file.write("Automatic cleanup is awesome!");

        // Even if an exception occurs, destructor is called

    }  // File automatically closed here

    std::cout << "  File automatically closed!\n";
}

void MemoryDemo::showMemoryLeaks() {
    std::cout << "\n=== Memory Leaks (DON'T DO THIS!) ===\n\n";

    // BAD: Raw pointer with new (manual memory management)
    std::cout << "BAD: Using raw new/delete\n";
    Person* rawPtr = new Person("David (RAW)", 35);
    rawPtr->celebrate();
    delete rawPtr;  // Easy to forget! Memory leak if you don't delete!

    std::cout << "\nGOOD: Using smart pointers\n";
    auto smartPtr = std::make_unique<Person>("Emma (SMART)", 35);
    smartPtr->celebrate();
    // Automatically cleaned up, no delete needed!
}

void MemoryDemo::runAll() {
    std::cout << "\n╔════════════════════════════════════════╗\n";
    std::cout << "║  C++ Memory Management Demonstrations  ║\n";
    std::cout << "╚════════════════════════════════════════╝\n";

    demonstrateUniquePtr();
    demonstrateSharedPtr();
    demonstrateWeakPtr();
    demonstrateRAII();
    showMemoryLeaks();

    std::cout << "\n=== Summary ===\n";
    std::cout << "✓ Use unique_ptr for exclusive ownership\n";
    std::cout << "✓ Use shared_ptr when multiple owners needed\n";
    std::cout << "✓ Use weak_ptr to break circular references\n";
    std::cout << "✓ Follow RAII: acquire in constructor, release in destructor\n";
    std::cout << "✓ AVOID raw new/delete - use smart pointers!\n";
}
