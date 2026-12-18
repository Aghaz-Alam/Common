/*
Problem 15: Shared Resource Manager — Multiple Owners
Concepts: shared_ptr, weak_ptr, Ownership Management, Reference Counting.

File: 15_Shared_Ptr_Resource_Manager.cpp

Problem Statement
Create a class named ResourceManager that manages a shared resource accessed by multiple independent clients.

Requirements:
1. Create a Resource class containing resource details.
2. Create multiple client objects that share the same Resource using std::shared_ptr.
3. Implement functions to access and display the shared resource.
4. Display the reference count after each client receives ownership.
5. Implement a non-owning observer using std::weak_ptr.
6. Demonstrate resource destruction after all shared owners release ownership.
7. Explain when shared ownership is appropriate and when unique ownership is preferable.
*/


#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Resource {
private:
    int resourceId;
    std::string resourceName;

public:
    Resource(int id, std::string name)
        : resourceId(id), resourceName(name) {
        std::cout << "Resource Constructor Called" << std::endl;
    }

    void display() const {
        std::cout << "Resource ID: " << resourceId << std::endl;
        std::cout << "Resource Name: " << resourceName << std::endl;
    }

    ~Resource() {
        std::cout << "Resource Destructor Called" << std::endl;
    }
};

class ResourceManager {
private:
    std::shared_ptr<Resource> resource;

public:
    void createResource(int id, std::string name) {
        resource = std::make_shared<Resource>(id, name);
    }

    std::shared_ptr<Resource> getResource() const {
        return resource;
    }

    void displayResource() const {
        if (resource) {
            resource->display();
        } else {
            std::cout << "No Resource Available" << std::endl;
        }
    }

    int useCount() const {
        return resource.use_count();
    }

    void releaseResource() {
        resource.reset();
    }
};

class Client {
private:
    std::shared_ptr<Resource> resource;

public:
    Client(std::shared_ptr<Resource> resource)
        : resource(std::move(resource)) {
        std::cout << "Client Constructor Called" << std::endl;
    }

    void displayResource() const {
        if (resource) {
            resource->display();
        } else {
            std::cout << "Client Has No Resource" << std::endl;
        }
    }

    void releaseResource() {
        resource.reset();
        std::cout << "Client Released Resource Ownership"
                  << std::endl;
    }

    ~Client() {
        std::cout << "Client Destructor Called" << std::endl;
    }
};

class ResourceObserver {
private:
    std::weak_ptr<Resource> resource;

public:
    void observeResource(const std::shared_ptr<Resource>& resource) {
        this->resource = resource;
        std::cout << "Observer Connected to Resource" << std::endl;
    }

    void displayResource() const {
        std::shared_ptr<Resource> sharedResource = resource.lock();

        if (sharedResource) {
            std::cout << "Observer Accessing Resource:"
                      << std::endl;
            sharedResource->display();
        } else {
            std::cout << "Observed Resource is No Longer Available"
                      << std::endl;
        }
    }

    bool isExpired() const {
        return resource.expired();
    }
};

int main() {

    ResourceManager manager;

    // Create the shared resource
    manager.createResource(101, "Database Connection");

    std::cout << "\n--- Initial Resource Ownership ---"
              << std::endl;
    std::cout << "Reference Count: "
              << manager.useCount() << std::endl;

    // Create an observer
    ResourceObserver observer;

    observer.observeResource(manager.getResource());

    std::cout << "\n--- After Creating Observer ---"
              << std::endl;
    std::cout << "Reference Count: "
              << manager.useCount() << std::endl;

    // Create Client 1
    Client client1(manager.getResource());

    std::cout << "\n--- After Client 1 Receives Resource ---"
              << std::endl;
    std::cout << "Reference Count: "
              << manager.useCount() << std::endl;

    // Create Client 2
    Client client2(manager.getResource());

    std::cout << "\n--- After Client 2 Receives Resource ---"
              << std::endl;
    std::cout << "Reference Count: "
              << manager.useCount() << std::endl;

    // Access the same resource through different clients
    std::cout << "\n--- Client 1 Accessing Resource ---"
              << std::endl;
    client1.displayResource();

    std::cout << "\n--- Client 2 Accessing Resource ---"
              << std::endl;
    client2.displayResource();

    // Access resource through non-owning observer
    std::cout << "\n--- Observer Accessing Resource ---"
              << std::endl;
    observer.displayResource();

    std::cout << "\nReference Count After Observer Access: "
              << manager.useCount() << std::endl;

    // Release ownership from ResourceManager
    manager.releaseResource();

    std::cout << "\n--- After Manager Releases Ownership ---"
              << std::endl;
    std::cout << "Observer Expired: "
              << (observer.isExpired() ? "Yes" : "No")
              << std::endl;

    // Release ownership from Client 1
    client1.releaseResource();

    std::cout << "\n--- After Client 1 Releases Ownership ---"
              << std::endl;
    client2.displayResource();

    // Release ownership from Client 2
    client2.releaseResource();

    std::cout << "\n--- After Client 2 Releases Ownership ---"
              << std::endl;

    // Check observer after resource destruction
    std::cout << "Observer Expired: "
              << (observer.isExpired() ? "Yes" : "No")
              << std::endl;

    observer.displayResource();

    std::cout << "\n--- End of Main ---" << std::endl;

    return 0;
}
/*
Resource Constructor Called

--- Initial Resource Ownership ---
Reference Count: 1
Observer Connected to Resource

--- After Creating Observer ---
Reference Count: 1
Client Constructor Called

--- After Client 1 Receives Resource ---
Reference Count: 2
Client Constructor Called

--- After Client 2 Receives Resource ---
Reference Count: 3

--- Client 1 Accessing Resource ---
Resource ID: 101
Resource Name: Database Connection

--- Client 2 Accessing Resource ---
Resource ID: 101
Resource Name: Database Connection

--- Observer Accessing Resource ---
Observer Accessing Resource:
Resource ID: 101
Resource Name: Database Connection

Reference Count After Observer Access: 3

--- After Manager Releases Ownership ---
Observer Expired: No
Client Released Resource Ownership

--- After Client 1 Releases Ownership ---
Resource ID: 101
Resource Name: Database Connection
Client Released Resource Ownership
Resource Destructor Called

--- After Client 2 Releases Ownership ---
Observer Expired: Yes
Observed Resource is No Longer Available

--- End of Main ---
Client Destructor Called
Client Destructor Called


---------------------------------------
When should we use shared_ptr?
Use it when multiple independent objects genuinely need to share responsibility for 
an object's lifetime.

Examples:
- Shared database connection or resource manager.
- Shared configuration object.
- Objects used by multiple components with independent lifetimes.

------------------------------------------
When should we use unique_ptr?
Use it when one object is responsible for owning and managing another object.

Examples:
- A DeviceManager exclusively owns a Device.
- A Car exclusively owns its Engine.
- A class owns a dynamically allocated internal resource.

Important:A useful design rule: prefer unique_ptr by default and use shared_ptr when 
shared ownership is actually required.

-------------------------------------------
Q1. Why are we using shared_ptr in the ResourceManager example?
Because the manager and multiple clients share ownership of the same Resource object.

Q2. Does getResource() create a new Resource object?
No. It returns a copy of the shared pointer, creating another owner of the existing 
Resource object.

Q3. Why does the reference count remain unchanged when the observer receives the resource?
Because the observer uses weak_ptr, which does not participate in shared ownership.

Q4. What happens when ResourceManager releases ownership?
The manager's ownership is removed, but the Resource remains alive because 
the clients still own it.

Q5. What happens when the last client releases ownership?
The reference count reaches zero, and the Resource destructor executes automatically.

Q6. Why do we use weak_ptr::lock()?
It safely attempts to obtain shared ownership so the observer can access the resource if it still exists.

Q7. Why use std::move() in the Client constructor?
To transfer ownership from the constructor's local shared_ptr parameter into the 
member variable without making another shared-pointer copy.

Q8. Can we use unique_ptr for this ResourceManager example?
Not with the same shared-ownership design. 
If multiple clients need to own the resource independently, shared_ptr is suitable. 
If the manager alone owns it and clients only borrow it, an exclusive-ownership design 
using unique_ptr and non-owning references may be better.

Key takeaway: The ResourceManager initially owns the resource, clients share ownership 
through shared_ptr, and the observer monitors it through weak_ptr. 
The Resource is automatically destroyed when the manager and all clients have released 
their ownership.
*/