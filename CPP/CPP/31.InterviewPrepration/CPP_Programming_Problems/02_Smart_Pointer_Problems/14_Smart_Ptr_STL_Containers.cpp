/*
Problem 14: Smart Pointers with STL Containers
Concepts: vector, unique_ptr, make_unique, Move Semantics, Ownership Management.

File: 14_Smart_Ptr_STL_Containers.cpp

Problem Statement
Create a class named Employee and manage multiple Employee objects using std::vector<std::unique_ptr<Employee>>.

Requirements:
1. Create an Employee class containing employee ID and name.
2. Create a vector of std::unique_ptr<Employee>.
3. Insert dynamically created Employee objects into the vector.
4. Display all Employee details using a loop.
5. Demonstrate why std::move is required when transferring an existing unique_ptr into the vector.
6. Remove an Employee object from the vector and observe destructor execution.
7. Explain how the vector automatically manages the lifetime of its stored objects.
*/


#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <utility>

class Employee {
private:
    int employeeId;
    std::string employeeName;

public:
    Employee(int id, std::string name)
        : employeeId(id), employeeName(name) {
        std::cout << "Employee Constructor Called: "
                  << employeeName << std::endl;
    }

    void display() const {
        std::cout << "Employee ID: " << employeeId << std::endl;
        std::cout << "Employee Name: " << employeeName << std::endl;
    }

    ~Employee() {
        std::cout << "Employee Destructor Called: "
                  << employeeName << std::endl;
    }
};

int main() {

    // Create a vector of unique_ptr<Employee>
    std::vector<std::unique_ptr<Employee>> employees;

    // Insert Employee objects using make_unique
    employees.push_back(
        std::make_unique<Employee>(101, "John")
    );

    employees.push_back(
        std::make_unique<Employee>(102, "David")
    );

    employees.push_back(
        std::make_unique<Employee>(103, "Smith")
    );

    std::cout << "\n--- Initial Employee List ---" << std::endl;

    for (const auto& employee : employees) {
        employee->display();
        std::cout << std::endl;
    }

    // Create an Employee using an existing unique_ptr
    std::unique_ptr<Employee> employee4 =
        std::make_unique<Employee>(104, "Robert");

    std::cout << "\n--- Before Transferring Ownership ---"
              << std::endl;

    if (employee4) {
        std::cout << "employee4 Owns the Employee Object"
                  << std::endl;
    }

    // Transfer ownership into the vector
    employees.push_back(std::move(employee4));

    std::cout << "\n--- After Transferring Ownership ---"
              << std::endl;

    if (!employee4) {
        std::cout << "employee4 is Empty" << std::endl;
    }

    std::cout << "Total Employees: "
              << employees.size() << std::endl;

    // Display all employees
    std::cout << "\n--- Updated Employee List ---" << std::endl;

    for (const auto& employee : employees) {
        employee->display();
        std::cout << std::endl;
    }

    // Remove the second Employee (David)
    std::cout << "\n--- Removing Employee at Index 1 ---"
              << std::endl;

    employees.erase(employees.begin() + 1);

    std::cout << "\n--- Employee List After Removal ---"
              << std::endl;

    for (const auto& employee : employees) {
        employee->display();
        std::cout << std::endl;
    }

    std::cout << "Total Employees: "
              << employees.size() << std::endl;

    std::cout << "\n--- Leaving Main Scope ---" << std::endl;

    // Remaining Employee objects are automatically destroyed.

    return 0;
}
/*
Employee Constructor Called: John
Employee Constructor Called: David
Employee Constructor Called: Smith

--- Initial Employee List ---
Employee ID: 101
Employee Name: John

Employee ID: 102
Employee Name: David

Employee ID: 103
Employee Name: Smith

Employee Constructor Called: Robert

--- Before Transferring Ownership ---
employee4 Owns the Employee Object

--- After Transferring Ownership ---
employee4 is Empty
Total Employees: 4

--- Updated Employee List ---
Employee ID: 101
Employee Name: John

Employee ID: 102
Employee Name: David

Employee ID: 103
Employee Name: Smith

Employee ID: 104
Employee Name: Robert

--- Removing Employee at Index 1 ---
Employee Destructor Called: David

--- Employee List After Removal ---
Employee ID: 101
Employee Name: John

Employee ID: 103
Employee Name: Smith

Employee ID: 104
Employee Name: Robert

Total Employees: 3

--- Leaving Main Scope ---
Employee Destructor Called: John
Employee Destructor Called: Smith
Employee Destructor Called: Robert

------------------------------------------------

Q1. Can we store unique_ptr objects inside a vector?
Yes. A vector can store move-only types such as unique_ptr.

Q2. Why can't we copy a unique_ptr into a vector?
Because unique_ptr supports exclusive ownership and does not allow copying. 
We must transfer ownership using std::move().

Q3. Why is std::move() not required with make_unique() in push_back()?
Because make_unique() returns a temporary rvalue, which can be moved automatically into 
the vector.

Q4. What happens when we erase a unique_ptr from a vector?
The removed smart pointer releases ownership. 
If it is the last owner, the managed Employee object is destroyed.

Q5. What happens when the vector goes out of scope?
The vector destroys its elements. 
Each unique_ptr automatically destroys its managed Employee object.

Q6. Does vector reallocation affect the Employee objects?
Vector reallocation moves its unique_ptr elements to new storage. 
The separately allocated Employee objects remain at their existing addresses.

Q7. Why use const auto& in the display loop?
It avoids copying the smart pointer and prevents ownership modification through the loop variable.

Q8. Can a vector of unique_ptr contain duplicate Employee objects?
Yes. It can contain multiple objects with identical data, but each unique_ptr must 
have exclusive ownership of its own managed object.

Q9. Can we use shared_ptr instead?
Yes, if multiple parts of the program need shared ownership. 
If the vector is responsible for owning each Employee, unique_ptr is generally more appropriate.

7. Important Concepts to Remember
- vector<unique_ptr<Employee>> stores multiple exclusively owned Employee objects.
- make_unique() creates Employee objects dynamically.
- Temporary unique_ptr objects can be moved automatically into the vector.
- Existing named unique_ptr variables require std::move() for ownership transfer.
- erase() removes an element and releases its ownership.
- Vector destruction automatically destroys its remaining managed objects.
- No manual delete is required.

Important: Combining std::vector and std::unique_ptr provides a convenient way to 
manage collections of dynamically allocated objects with clear ownership, move semantics, 
and automatic cleanup.
*/