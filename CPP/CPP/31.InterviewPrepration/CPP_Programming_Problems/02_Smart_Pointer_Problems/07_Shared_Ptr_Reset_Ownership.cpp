/*
Problem 7: Shared Pointer — Reset and Ownership Management
Concepts: shared_ptr, reset(), use_count(), Ownership Release.

File: 07_Shared_Ptr_Reset_Ownership.cpp

Problem Statement
Create a class named ResourceManager that demonstrates ownership management using std::shared_ptr.

Requirements:
1. Create a Resource class with a constructor and destructor.
2. Create multiple shared pointers referring to the same Resource object.
3. Demonstrate how reset() releases ownership from a shared pointer.
4. Demonstrate creating a new Resource using reset(new Resource(...)).
5. Display reference counts before and after reset operations.
6. Demonstrate when the Resource destructor is called.
7. Explain the difference between reset() and simply assigning another shared pointer.
*/


#include <iostream>
#include <memory>

class Resource {
  private:
    int resourceId;

  public:
    Resource(int id) : resourceId(id) {
        std::cout << "Resource " << resourceId << " Constructor Called" << std::endl;
    }

    void display() const {
        std::cout << "Resource ID: " << resourceId << std::endl;
    }

    ~Resource() {
        std::cout << "Resource " << resourceId << " Destructor Called" << std::endl;
    }
};

int main() {

    // Create the first Resource
    std::shared_ptr<Resource> resource1 = std::make_shared<Resource>(101);

    std::cout << "\n--- Initial Ownership ---" << std::endl;
    std::cout << "resource1 Count: " << resource1.use_count() << std::endl;

    // Share ownership with resource2
    std::shared_ptr<Resource> resource2 = resource1;

    // Share ownership with resource3
    std::shared_ptr<Resource> resource3 = resource1;

    std::cout << "\n--- After Sharing Ownership ---" << std::endl;
    std::cout << "resource1 Count: " << resource1.use_count() << std::endl;
    std::cout << "resource2 Count: " << resource2.use_count() << std::endl;
    std::cout << "resource3 Count: " << resource3.use_count() << std::endl;

    // Release ownership from resource2
    resource2.reset();

    std::cout << "\n--- After resource2.reset() ---" << std::endl;
    std::cout << "resource1 Count: " << resource1.use_count() << std::endl;
    std::cout << "resource2 Count: " << resource2.use_count() << std::endl;
    std::cout << "resource3 Count: " << resource3.use_count() << std::endl;

    // Release ownership from resource1
    resource1.reset();

    std::cout << "\n--- After resource1.reset() ---" << std::endl;
    std::cout << "resource3 Count: " << resource3.use_count() << std::endl;

    // resource3 is still the owner of Resource 101
    resource3->display();

    // Create a new Resource and assign it to resource3
    resource3.reset(new Resource(202));

    std::cout << "\n--- After resource3.reset(new Resource(202)) ---" << std::endl;
    std::cout << "resource3 Count: " << resource3.use_count() << std::endl;

    resource3->display();

    // Release ownership of Resource 202
    resource3.reset();

    std::cout << "\n--- After Final reset() ---" << std::endl;
    std::cout << "resource3 Count: " << resource3.use_count() << std::endl;

    return 0;
}
/*
Resource 101 Constructor Called

--- Initial Ownership ---
resource1 Count: 1

--- After Sharing Ownership ---
resource1 Count: 3
resource2 Count: 3
resource3 Count: 3

Resource 101 Destructor Called

--- After resource2.reset() ---
resource1 Count: 2
resource2 Count: 0
resource3 Count: 2

--- After resource1.reset() ---
resource3 Count: 1
Resource ID: 101
Resource 202 Constructor Called
Resource 101 Destructor Called

--- After resource3.reset(new Resource(202)) ---
resource3 Count: 1
Resource ID: 202
Resource 202 Destructor Called

--- After Final reset() ---
resource3 Count: 0
*/