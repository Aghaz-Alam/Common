/*
Problem 18: Smart Pointer and Rule of Zero — Resource Manager
Concepts: Rule of Zero, unique_ptr, vector, RAII, Automatic Resource Management.

File: 18_Smart_Ptr_Rule_of_Zero_Resource_Manager.cpp

Problem Statement
Create a class named ResourceManager that manages multiple dynamically allocated resources using standard library smart pointers.

Requirements:
1. Create a Resource class with a constructor and destructor.
2. Create a ResourceManager class containing std::vector<std::unique_ptr<Resource>>.
3. Implement a function to add new resources using std::make_unique.
4. Implement a function to display all resources.
5. Demonstrate move semantics when transferring ownership of a Resource.
6. Do not implement a custom destructor, copy constructor, copy assignment operator, move constructor, or move assignment operator.
7. Explain why ResourceManager follows the Rule of Zero.
*/


/*
Problem 18: Smart Pointer and Rule of Zero — Resource Manager
File: 18_Smart_Ptr_Rule_of_Zero_Resource_Manager.cpp

Concepts:
Rule of Zero, unique_ptr, vector, RAII,
Move Semantics, Automatic Resource Management
*/

#include <iostream>
#include <memory>
#include <vector>
#include <string>

class Resource {
  private:
    int resourceID;
    std::string resourceName;

  public:
    Resource(int id, const std::string& name): resourceID(id), resourceName(name) {
        std::cout << "Resource " << resourceID << " created: " << resourceName << '\n';
    }

    void display() const {
        std::cout << "Resource ID: " << resourceID << '\n';
        std::cout << "Resource Name: " << resourceName << '\n';
    }

    ~Resource() {
        std::cout << "Resource " << resourceID << " destroyed: " << resourceName << '\n';
    }
};

class ResourceManager {
  private:
    std::vector<std::unique_ptr<Resource>> resources;

  public:
    // Add a new resource
    void addResource(int id, const std::string& name) {
        resources.push_back(std::make_unique<Resource>(id, name));
    }

    // Add an existing resource by transferring ownership
    void addResource(std::unique_ptr<Resource> resource) {
        resources.push_back(std::move(resource));
    }

    // Display all resources
    void displayResources() const {
        std::cout << "\nDisplaying Resources:\n";

        for (const auto& resource : resources) {
            if (resource) {
                resource->display();
                std::cout << "------------------\n";
            }
        }
    }
};

int main() {
    ResourceManager manager;

    // Add resources using make_unique
    manager.addResource(101, "Database");
    manager.addResource(102, "Network");
    manager.addResource(103, "Storage");

    manager.displayResources();

    // Create a resource independently
    std::unique_ptr<Resource> externalResource = std::make_unique<Resource>(104, "Security");

    std::cout << "\nBefore ownership transfer:\n";
    std::cout << "externalResource is " << (externalResource ? "not empty" : "empty") << '\n';

    // Transfer ownership to ResourceManager
    manager.addResource(std::move(externalResource));

    std::cout << "\nAfter ownership transfer:\n";
    std::cout << "externalResource is " << (externalResource ? "not empty" : "empty") << '\n';

    manager.displayResources();

    std::cout << "\nEnd of main()\n";

    return 0;
}
