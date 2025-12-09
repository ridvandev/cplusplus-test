#include <memory>

#include <gtest/gtest.h>

#include "memory_demo.h"

// ============================================
// Tests for unique_ptr
// ============================================

TEST(MemoryManagementTest, UniquePtrCreation) {
    auto person = std::make_unique<Person>("Test", 20);
    EXPECT_EQ(person->getName(), "Test");
    EXPECT_EQ(person->getAge(), 20);
}

TEST(MemoryManagementTest, UniquePtrMove) {
    auto person1 = std::make_unique<Person>("Alice", 25);
    auto person2 = std::move(person1);

    EXPECT_EQ(person1, nullptr);  // Moved from
    EXPECT_NE(person2, nullptr);  // Now owns the object
    EXPECT_EQ(person2->getName(), "Alice");
}

TEST(MemoryManagementTest, UniquePtrRelease) {
    auto person = std::make_unique<Person>("Bob", 30);
    Person* rawPtr = person.release();  // Gives up ownership

    EXPECT_EQ(person, nullptr);
    EXPECT_NE(rawPtr, nullptr);

    delete rawPtr;  // Must manually delete after release
}

// ============================================
// Tests for shared_ptr
// ============================================

TEST(MemoryManagementTest, SharedPtrRefCount) {
    auto person1 = std::make_shared<Person>("Carol", 28);
    EXPECT_EQ(person1.use_count(), 1);

    {
        auto person2 = person1;  // Share ownership
        EXPECT_EQ(person1.use_count(), 2);
        EXPECT_EQ(person2.use_count(), 2);
    }  // person2 destroyed

    EXPECT_EQ(person1.use_count(), 1);
}

TEST(MemoryManagementTest, SharedPtrMultipleOwners) {
    std::shared_ptr<Person> ptr1;
    std::shared_ptr<Person> ptr2;

    {
        auto person = std::make_shared<Person>("David", 35);
        ptr1 = person;
        ptr2 = person;
        EXPECT_EQ(person.use_count(), 3);
    }

    EXPECT_EQ(ptr1.use_count(), 2);
    EXPECT_EQ(ptr1->getName(), "David");
}

// ============================================
// Tests for weak_ptr
// ============================================

TEST(MemoryManagementTest, WeakPtrBasic) {
    std::weak_ptr<Person> weakPerson;

    {
        auto person = std::make_shared<Person>("Emma", 32);
        weakPerson = person;

        EXPECT_FALSE(weakPerson.expired());
        EXPECT_EQ(person.use_count(), 1);  // weak_ptr doesn't increase count
    }

    EXPECT_TRUE(weakPerson.expired());  // Object destroyed
}

TEST(MemoryManagementTest, WeakPtrLock) {
    std::weak_ptr<Person> weakPerson;
    auto person = std::make_shared<Person>("Frank", 40);
    weakPerson = person;

    auto locked = weakPerson.lock();
    EXPECT_NE(locked, nullptr);
    EXPECT_EQ(locked->getName(), "Frank");
    EXPECT_EQ(person.use_count(), 2);  // locked is a shared_ptr
}

// ============================================
// Tests for RAII
// ============================================

TEST(MemoryManagementTest, FileHandlerRAII) {
    {
        FileHandler file("test.txt");
        EXPECT_TRUE(file.isFileOpen());
        file.write("Test data");
    }  // File should be closed here

    // Test passes if no memory leaks
    SUCCEED();
}

TEST(MemoryManagementTest, FileHandlerMove) {
    FileHandler file1("file1.txt");
    FileHandler file2 = std::move(file1);

    EXPECT_FALSE(file1.isFileOpen());  // Moved from
    EXPECT_TRUE(file2.isFileOpen());   // Now owns the resource
}

// ============================================
// Test Person class
// ============================================

TEST(MemoryManagementTest, PersonCelebrate) {
    Person person("Grace", 21);
    EXPECT_EQ(person.getAge(), 21);

    person.celebrate();
    EXPECT_EQ(person.getAge(), 22);

    person.celebrate();
    EXPECT_EQ(person.getAge(), 23);
}
