/*
Problem 6: Shared Pointer — Reference Counting
Concepts: shared_ptr, use_count(), Reference Counting, Ownership Lifetime.

File: 06_Shared_Ptr_Reference_Counting.cpp

Problem Statement
Create a class named Resource and demonstrate how reference counting works with std::shared_ptr.

Requirements:
1. Create a Resource class with a constructor and destructor.
2. Create a shared pointer using std::make_shared.
3. Create additional shared pointers by copying the original shared pointer.
4. Display the reference count after each ownership operation.
5. Demonstrate how reference counting changes when a shared pointer is reset.
6. Demonstrate object destruction when the reference count reaches zero.
7. Explain how shared_ptr manages resource lifetime.
*/


#include <iostream>
#include <memory>

class Resource {
  public:
    Resource() {
        std::cout << "Resource Constructor Called" << std::endl;
    }

    ~Resource() {
        std::cout << "Resource Destructor Called" << std::endl;
    }

    void display() const {
        std::cout << "Resource is being used." << std::endl;
    }
};

int main() {

    // Create the first shared pointer
    std::shared_ptr<Resource> resource1 = std::make_shared<Resource>();

    std::cout << "\n--- After Creating resource1 ---" << std::endl;
    std::cout << "Reference Count: " << resource1.use_count() << std::endl;

    // Copy resource1 into resource2
    std::shared_ptr<Resource> resource2 = resource1;

    std::cout << "\n--- After Creating resource2 ---" << std::endl;
    std::cout << "Reference Count: " << resource1.use_count() << std::endl;

    // Copy resource1 into resource3
    std::shared_ptr<Resource> resource3 = resource1;

    std::cout << "\n--- After Creating resource3 ---" << std::endl;
    std::cout << "Reference Count: " << resource1.use_count() << std::endl;

    // Access the same resource through different pointers
    std::cout << "\n--- Accessing Resource ---" << std::endl;
    resource1->display();
    resource2->display();
    resource3->display();

    // Release ownership from resource2
    resource2.reset();

    std::cout << "\n--- After Resetting resource2 ---" << std::endl;
    std::cout << "resource1 Count: " << resource1.use_count() << std::endl;
    std::cout << "resource2 Count: " << resource2.use_count() << std::endl;
    std::cout << "resource3 Count: " << resource3.use_count() << std::endl;

    // Release ownership from resource1
    resource1.reset();

    std::cout << "\n--- After Resetting resource1 ---" << std::endl;
    std::cout << "resource3 Count: " << resource3.use_count() << std::endl;

    // Resource is still alive because resource3 owns it
    resource3->display();

    // Release the last shared owner
    resource3.reset();

    std::cout << "\n--- After Resetting resource3 ---" << std::endl;
    std::cout << "All shared owners have released ownership." << std::endl;

    return 0;
}
/*
Output:
Resource Constructor Called

--- After Creating resource1 ---
Reference Count: 1

--- After Creating resource2 ---
Reference Count: 2

--- After Creating resource3 ---
Reference Count: 3

--- Accessing Resource ---
Resource is being used.
Resource is being used.
Resource is being used.

--- After Resetting resource2 ---
resource1 Count: 2
resource2 Count: 0
resource3 Count: 2

--- After Resetting resource1 ---
resource3 Count: 1
Resource is being used.
Resource Destructor Called

--- After Resetting resource3 ---
All shared owners have released ownership.

------------------------------------------
How Does shared_ptr Manage Resource Lifetime?
Internally, shared_ptr uses a mechanism called a control block.
The control block maintains ownership information, including the shared reference count.

Simplified shared_ptr internal representation
Shared pointers               Control block
resource1                         3
resource2                     Shared ownership count
resource3
                             |
                         Resource object
                   The actual Resource instance

Conceptual illustration: all three shared pointers participate in ownership of one Resource object through shared ownership bookkeeping.
The simplified process:
1. When the first shared_ptr is created, the shared ownership count starts at 1.
2. Copying a shared_ptr increases the count.
3. Releasing a shared_ptr decreases the count.
4. When the count reaches zero, the managed object is destroyed.
The control block can also contain other information, such as the weak reference count and 
custom deleter.

---------------------------------------------------
Q1. What is reference counting in C++?
Reference counting is a mechanism used by shared_ptr to track how many shared owners 
currently own a resource.

Q2. What happens when we copy a shared pointer?
Another shared owner is created, and the reference count increases.

Q3. What happens when the reference count reaches zero?
The managed object is automatically destroyed and its memory is released.

Q4. What is the purpose of use_count()?
It returns the number of shared owners of the managed object.

Q5. Does reset() destroy the object immediately?
Not necessarily. It releases ownership from that pointer. 
The object is destroyed only when the last shared owner releases ownership.

Q6. What is a control block?
A control block is an internal structure used by shared_ptr to maintain ownership information, 
reference counts, and other resource-management information.

Q7. What happens if a shared pointer goes out of scope?
Its destructor runs and releases its ownership. 
If it was the last owner, the managed object is destroyed.

Q8. Is use_count() always reliable for deciding whether an object is safe to access in 
multithreaded code?
No. The count can change due to other owners. 
It should not be used as a synchronization mechanism or as proof that an object will remain alive.
*/