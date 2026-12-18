/*
Problem 5: Shared Pointer — Shared Resource Management
Concepts: shared_ptr, make_shared, Shared Ownership, Reference Counting.

File: 05_Shared_Ptr_Resource_Management.cpp

Problem Statement
Create a class named Employee and demonstrate how multiple objects can share ownership of the same employee record using std::shared_ptr.

Requirements:
1. Create an Employee class containing employee ID and name.
2. Create a std::shared_ptr<Employee> using std::make_shared.
3. Assign the same shared pointer to multiple shared pointer variables.
4. Display employee details through different shared pointers.
5. Demonstrate how use_count() changes when ownership is shared.
6. Demonstrate that the Employee object is destroyed only when the last shared owner is destroyed.
7. Explain the difference between shared ownership and exclusive ownership.
*/


#include <iostream>
#include <memory>
#include <string>

class Employee {
  private:
    int employeeId;
    std::string employeeName;

  public:
    Employee(int id, std::string name)
        : employeeId(id), employeeName(name) {
        std::cout << "Employee Constructor Called" << std::endl;
    }

    void display() const {
        std::cout << "Employee ID: " << employeeId << std::endl;
        std::cout << "Employee Name: " << employeeName << std::endl;
    }

    ~Employee() {
        std::cout << "Employee Destructor Called" << std::endl;
    }
};

int main() {

    // Create a shared pointer
    std::shared_ptr<Employee> employee1 = std::make_shared<Employee>(101, "John");

    std::cout << "\n--- Initial Ownership ---" << std::endl;
    std::cout << "Use Count: " << employee1.use_count() << std::endl;

    // Share ownership with employee2
    std::shared_ptr<Employee> employee2 = employee1;

    std::cout << "\n--- After Sharing with employee2 ---" << std::endl;
    std::cout << "Employee1 Use Count: " << employee1.use_count() << std::endl;
    std::cout << "Employee2 Use Count: " << employee2.use_count() << std::endl;

    // Share ownership with employee3
    std::shared_ptr<Employee> employee3 = employee1;

    std::cout << "\n--- After Sharing with employee3 ---" << std::endl;
    std::cout << "Employee1 Use Count: " << employee1.use_count() << std::endl;
    std::cout << "Employee2 Use Count: " << employee2.use_count() << std::endl;
    std::cout << "Employee3 Use Count: " << employee3.use_count() << std::endl;

    // Access the same Employee object through different pointers
    std::cout << "\n--- Employee Details Through Different Pointers ---" << std::endl;

    std::cout << "\nThrough employee1:" << std::endl;
    employee1->display();

    std::cout << "\nThrough employee2:" << std::endl;
    employee2->display();

    std::cout << "\nThrough employee3:" << std::endl;
    employee3->display();

    // Release ownership from employee2
    employee2.reset();

    std::cout << "\n--- After Resetting employee2 ---" << std::endl;
    std::cout << "Employee1 Use Count: " << employee1.use_count() << std::endl;
    std::cout << "Employee2 Use Count: " << employee2.use_count() << std::endl;
    std::cout << "Employee3 Use Count: " << employee3.use_count() << std::endl;

    // Release ownership from employee1
    employee1.reset();

    std::cout << "\n--- After Resetting employee1 ---" << std::endl;
    std::cout << "Employee3 Use Count: " << employee3.use_count() << std::endl;

    // Employee is still alive because employee3 owns it
    employee3->display();

    // Release the last owner
    employee3.reset();

    std::cout << "\n--- After Resetting employee3 ---" << std::endl;
    std::cout << "All shared owners have released ownership." << std::endl;

    return 0;
}
/*
Output:
Employee Constructor Called

--- Initial Ownership ---
Use Count: 1

--- After Sharing with employee2 ---
Employee1 Use Count: 2
Employee2 Use Count: 2

--- After Sharing with employee3 ---
Employee1 Use Count: 3
Employee2 Use Count: 3
Employee3 Use Count: 3

--- Employee Details Through Different Pointers ---

Through employee1:
Employee ID: 101
Employee Name: John

Through employee2:
Employee ID: 101
Employee Name: John

Through employee3:
Employee ID: 101
Employee Name: John

--- After Resetting employee2 ---
Employee1 Use Count: 2
Employee2 Use Count: 0
Employee3 Use Count: 2

--- After Resetting employee1 ---
Employee3 Use Count: 1
Employee ID: 101
Employee Name: John
Employee Destructor Called

--- After Resetting employee3 ---
All shared owners have released ownership.

-----------------------------------------------
A. What is std::shared_ptr?
std::shared_ptr is a smart pointer that allows multiple pointers to share ownership of the 
same dynamically allocated object.
The object remains alive as long as at least one shared_ptr owns it.
When the last owning shared_ptr releases ownership, the object is automatically destroyed.


--------------------------------------------
B. What is std::make_shared?
std::make_shared creates an object and returns a shared_ptr that owns it.
std::shared_ptr<Employee> employee1 = std::make_shared<Employee>(101, "John");

Here:
- An Employee object is created.
- Employee ID is initialized to 101.
- Employee name is initialized to "John".
- employee1 becomes its first owner.
- The initial reference count is 1.


---------------------------------------------------
C. How does shared ownership work?
std::shared_ptr<Employee> employee2 = employee1;

This does not create another Employee object.

Instead, employee2 shares ownership of the same Employee object.
Shared ownership
                             One Employee object
                             ID: 101 · Name: John
                            /           |        \
                           /            |         \
                     employee1      employee2    employee3
                       Owner           Owner       Owner

Three shared pointers, but only one Employee object.
-------------------------------------------------------
D. What is use_count()?
use_count() returns the number of shared_ptr instances currently sharing ownership of the same object.
employee1.use_count();

In this program:
Operation	            Reference count
Create employee1	        1
Copy into employee2	        2
Copy into employee3	        3
Reset employee2	            2
Reset employee1	            1
Reset employee3	        0 — object destroyed

Important: use_count() is commonly called the reference count. 
It counts shared owners, not the number of times the object is accessed.

----------------------------------------------
E. What does reset() do?
reset() releases the ownership held by that particular shared_ptr.
employee2.reset();

After this:
- employee2 no longer owns the Employee object.
- employee2.use_count() returns 0.
- Other shared pointers continue owning the object.
- The Employee object is not destroyed yet because other owners still exist.
When the last owner calls reset(), the Employee object is destroyed.
-----------------------------------------------

Q1. What is the difference between unique_ptr and shared_ptr?
unique_ptr provides exclusive ownership, whereas shared_ptr allows multiple pointers to 
share ownership of the same object.

Q2. What is reference counting?
Reference counting is a mechanism used by shared_ptr to track how many shared owners 
currently own an object.

Q3. What happens when a shared_ptr is copied?
The new pointer shares ownership of the same object, and the reference count increases.

Q4. What happens when a shared_ptr is reset?
That pointer releases its ownership. If it was the last owner, the managed object is destroyed.

Q5. Does copying a shared_ptr create another object?
No. It creates another owner of the same object.

Q6. Why is make_shared preferred?
It provides a convenient and exception-safe way to create an object managed by shared_ptr, 
typically with a single allocation for the object and its control block.

Q7. When should we use shared_ptr?
Use it when multiple independent parts of a program genuinely need to share responsibility for 
an object's lifetime.

Q8. Can shared_ptr cause memory leaks?
Yes. Circular ownership, where two or more objects hold shared_ptr instances to each other, 
can prevent their reference counts from reaching zero. weak_ptr can break such ownership cycles.

Important: In this program, three shared_ptr variables own one Employee object. 
The object is destroyed only after all three owners release their ownership.
*/