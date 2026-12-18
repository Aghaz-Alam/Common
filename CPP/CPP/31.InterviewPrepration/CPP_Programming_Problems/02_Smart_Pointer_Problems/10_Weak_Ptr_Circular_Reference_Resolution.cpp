/*
Problem 10: Resolve Circular References — Weak Pointer
Concepts: shared_ptr, weak_ptr, Circular Reference Prevention, Ownership Management.

File: 10_Weak_Ptr_Circular_Reference_Resolution.cpp

Problem Statement
Modify the Parent and Child classes to resolve the circular reference problem using std::weak_ptr.

Requirements:
1. Create a Parent class containing std::shared_ptr<Child>.
2. Create a Child class containing std::weak_ptr<Parent>.
3. Establish a relationship between Parent and Child.
4. Access the Parent object from Child using lock().
5. Demonstrate that the reference count does not increase because of weak_ptr.
6. Remove external shared pointers and observe destructor execution.
7. Explain how weak_ptr prevents circular ownership and memory leaks.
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

    void display() const {
        std::cout << "Parent Object is Available" << std::endl;
    }
};

class Child {
public:
    std::weak_ptr<Parent> parent;

    Child() {
        std::cout << "Child Constructor Called" << std::endl;
    }

    ~Child() {
        std::cout << "Child Destructor Called" << std::endl;
    }

    void displayParent() const {
        std::shared_ptr<Parent> sharedParent = parent.lock();

        if (sharedParent) {
            std::cout << "Parent Accessed Through Child:"
                      << std::endl;
            sharedParent->display();
        } else {
            std::cout << "Parent is No Longer Available"
                      << std::endl;
        }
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

    // Establish relationship
    parent->child = child;
    child->parent = parent;

    std::cout << "\n--- After Establishing Relationship ---"
              << std::endl;
    std::cout << "Parent Count: "
              << parent.use_count() << std::endl;
    std::cout << "Child Count: "
              << child.use_count() << std::endl;

    // Access Parent through Child using lock()
    std::cout << "\n--- Accessing Parent Through Child ---"
              << std::endl;

    child->displayParent();

    std::cout << "Parent Count After lock(): "
              << parent.use_count() << std::endl;

    // Remove external shared pointers
    parent.reset();

    std::cout << "\n--- After Resetting Parent Pointer ---"
              << std::endl;
    std::cout << "Child Count: "
              << child.use_count() << std::endl;

    // Parent is destroyed, but Child is still owned by child
    child->displayParent();

    // Release the last shared owner of Child
    child.reset();

    std::cout << "\n--- After Resetting Child Pointer ---"
              << std::endl;
    std::cout << "All objects have been released." << std::endl;

    return 0;
}
/*
Parent Constructor Called
Child Constructor Called

--- Initial Reference Counts ---
Parent Count: 1
Child Count: 1

--- After Establishing Relationship ---
Parent Count: 1
Child Count: 2

--- Accessing Parent Through Child ---
Parent Accessed Through Child:
Parent Object is Available
Parent Count After lock(): 1

Parent Destructor Called

--- After Resetting Parent Pointer ---
Child Count: 1
Parent is No Longer Available
Child Destructor Called

--- After Resetting Child Pointer ---
All objects have been released.



---------------------------------------
Q1. How does weak_ptr solve circular reference problems?
It allows one object to observe another without owning it. 
Therefore, it does not increase the shared ownership count or prevent object destruction.

Q2. Why does Parent's reference count remain 1?
Because Child stores a weak_ptr<Parent>, which does not increase Parent's shared ownership count.

Q3. Why does Child's reference count become 2?
Because both the external child pointer and parent->child own the Child object.

Q4. Can we access Parent directly using weak_ptr?
No. We must call lock() to obtain a shared_ptr before accessing the object.

Q5. What happens if lock() is called after Parent is destroyed?
It returns an empty shared_ptr.

Q6. Does weak_ptr destroy the object?
No. It only observes the object. The managed object is destroyed when its last shared owner 
releases ownership.

Q7. Is weak_ptr always required for Parent–Child relationships?
No. It depends on ownership design. 
Use weak_ptr when one side needs to observe the other without owning it.

9. Important Concept to Remember
Problem 9 — Circular Reference
Parent → shared_ptr → Child

Child → shared_ptr → Parent
Circular ownership

Problem 10 — Circular Reference Resolution
Parent → shared_ptr → Child

Child → weak_ptr → Parent
No circular ownership

Key takeaway: Use shared_ptr when an object needs to own a resource. 
Use weak_ptr when an object only needs to observe a resource managed by shared_ptr. 
This distinction prevents circular ownership and the associated memory leak.
*/