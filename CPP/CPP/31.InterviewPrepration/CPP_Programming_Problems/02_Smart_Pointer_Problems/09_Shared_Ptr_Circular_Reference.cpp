/*
Problem 9: Circular Reference Problem — Parent and Child
Concepts: shared_ptr, Circular References, Reference Counting, Memory Leaks.

File: 09_Shared_Ptr_Circular_Reference.cpp

Problem Statement
Create two classes named Parent and Child to demonstrate the circular reference problem caused by std::shared_ptr.

Requirements:
1. Create a Parent class containing std::shared_ptr<Child>.
2. Create a Child class containing std::shared_ptr<Parent>.
3. Establish a relationship between Parent and Child.
4. Display the reference counts of both objects.
5. Remove the external shared pointers.
6. Observe whether the destructors are called.
7. Explain why circular references prevent the reference count from reaching zero.
*/


#include <iostream>
#include <memory>

class Child;

class Parent {
public:
    std::shared_ptr<Child> child;

    Parent() {
        std::cout << "Parent Constructor Called" << std::endl;
    }

    ~Parent() {
        std::cout << "Parent Destructor Called" << std::endl;
    }
};

class Child {
public:
    std::shared_ptr<Parent> parent;

    Child() {
        std::cout << "Child Constructor Called" << std::endl;
    }

    ~Child() {
        std::cout << "Child Destructor Called" << std::endl;
    }
};

int main() {

    // Create Parent and Child objects
    std::shared_ptr<Parent> parent =
        std::make_shared<Parent>();

    std::shared_ptr<Child> child =
        std::make_shared<Child>();

    std::cout << "\n--- Initial Reference Counts ---" << std::endl;
    std::cout << "Parent Count: "
              << parent.use_count() << std::endl;
    std::cout << "Child Count: "
              << child.use_count() << std::endl;

    // Establish circular ownership
    parent->child = child;
    child->parent = parent;

    std::cout << "\n--- After Establishing Relationship ---"
              << std::endl;
    std::cout << "Parent Count: "
              << parent.use_count() << std::endl;
    std::cout << "Child Count: "
              << child.use_count() << std::endl;

    // Remove external shared pointers
    parent.reset();
    child.reset();

    std::cout << "\n--- After Resetting External Pointers ---"
              << std::endl;
    std::cout << "External shared pointers have been reset."
              << std::endl;

    std::cout << "Parent and Child destructors are not called."
              << std::endl;

    return 0;
}
/*
Output:
Parent Constructor Called
Child Constructor Called

--- Initial Reference Counts ---
Parent Count: 1
Child Count: 1

--- After Establishing Relationship ---
Parent Count: 2
Child Count: 2

--- After Resetting External Pointers ---
External shared pointers have been reset.
Parent and Child destructors are not called.

----------------------------------------------
Q1. What is a circular reference in C++?
It occurs when two or more objects hold shared ownership of each other, 
creating an ownership cycle.

Q2. Why does a circular reference cause a memory leak?
Because each object keeps the other's reference count above zero, preventing automatic 
destruction.

Q3. Why are destructors not called after resetting external pointers?
Because internal shared_ptr members still own the objects.

Q4. How do we solve circular references?
Use weak_ptr for a relationship that should observe an object without owning it.

Q5. Does weak_ptr increase the shared reference count?
No. It does not participate in shared ownership.

Q6. Can circular references occur with three or more objects?
Yes. Any ownership cycle involving shared_ptr can prevent reference counts from reaching zero.

Q7. Is using shared_ptr always the right choice for parent-child relationships?
No. Choose the pointer type according to ownership and lifetime requirements. 
If one object owns another, unique_ptr may be suitable. 

If objects genuinely share ownership, shared_ptr may be appropriate. 
Use weak_ptr for non-owning observation.

Important: shared_ptr manages resource lifetime through reference counting, 
but circular ownership can prevent the count from reaching zero. 

Use weak_ptr to break ownership cycles when one side only needs to observe the other.
*/