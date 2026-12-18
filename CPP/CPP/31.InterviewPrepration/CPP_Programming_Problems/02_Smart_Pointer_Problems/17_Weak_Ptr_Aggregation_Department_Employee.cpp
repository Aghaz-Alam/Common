/*
Problem 17: Smart Pointers and Aggregation — Department and Employees
Concepts: shared_ptr, weak_ptr, Aggregation, Ownership, Object Lifetime.

File: 17_Weak_Ptr_Aggregation_Department_Employee.cpp

Problem Statement
Create a Department class that maintains references to Employee objects using smart pointers.

Requirements:
1. Create an Employee class containing employee ID and name.
2. Create a Department class that maintains non-owning references to Employee objects using std::weak_ptr<Employee>.
3. Create Employee objects independently using std::make_shared.
4. Allow a Department to add and display employees.
5. Access employees using weak_ptr::lock().
6. Demonstrate that Employees can exist independently of the Department.
7. Explain why weak_ptr is suitable when the Department should not own Employee objects.
*/


/*
Problem 17: Smart Pointers and Aggregation — Department and Employees
File: 17_Weak_Ptr_Aggregation_Department_Employee.cpp

Concepts:
shared_ptr, weak_ptr, Aggregation, Non-owning Relationship,
Object Lifetime, weak_ptr::lock()
*/

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Employee {
  private:
    int employeeID;
    std::string name;

  public:
    Employee(int id, const std::string& name) : employeeID(id), name(name) {
        std::cout << "Employee " << name << " created\n";
    }

    void display() const {
        std::cout << "Employee ID: " << employeeID << '\n';
        std::cout << "Employee Name: " << name << '\n';
    }

    ~Employee() {
        std::cout << "Employee " << name << " destroyed\n";
    }
};

class Department {
  private:
    std::string departmentName;

    // Non-owning references to Employee objects
    std::vector<std::weak_ptr<Employee>> employees;

  public:
    Department(const std::string& name) : departmentName(name) {
        std::cout << "Department " << departmentName << " created\n";
    }

    // Add an employee without taking ownership
    void addEmployee(const std::shared_ptr<Employee>& employee) {
        employees.push_back(employee);
    }

    // Display employees that are still alive
    void displayEmployees() const {
        std::cout << "\nDepartment: " << departmentName << '\n';

        for (const auto& weakEmployee : employees) {
            std::shared_ptr<Employee> employee = weakEmployee.lock();

            if (employee) {
                employee->display();
                std::cout << "------------------\n";
            } else {
                std::cout << "Employee is no longer available\n";
            }
        }
    }

    ~Department() {
        std::cout << "Department " << departmentName << " destroyed\n";
    }
};

int main() {
    // Employees are created independently
    std::shared_ptr<Employee> employee1 = std::make_shared<Employee>(101, "Alice");

    std::shared_ptr<Employee> employee2 = std::make_shared<Employee>(102, "Bob");

    std::shared_ptr<Employee> employee3 = std::make_shared<Employee>(103, "Charlie");

    {
        Department department("Software Development");

        // Department stores non-owning references
        department.addEmployee(employee1);
        department.addEmployee(employee2);
        department.addEmployee(employee3);

        std::cout << "\nDisplaying employees:\n";
        department.displayEmployees();

        std::cout << "\nShared ownership counts:\n";
        std::cout << "Alice: " << employee1.use_count() << '\n';
        std::cout << "Bob: " << employee2.use_count() << '\n';
        std::cout << "Charlie: " << employee3.use_count() << '\n';

        // Release Alice's external shared ownership
        std::cout << "\nReleasing Alice's shared_ptr...\n";
        employee1.reset();

        // Department can no longer access Alice
        department.displayEmployees();

        std::cout << "\nBob and Charlie still exist independently.\n";
    }

    // Department is now destroyed, but employees remain alive
    std::cout << "\nDepartment scope ended.\n";

    employee2->display();
    employee3->display();

    std::cout << "\nReleasing remaining employees...\n";
    employee2.reset();
    employee3.reset();

    return 0;
}
/*
Employee Alice created
Employee Bob created
Employee Charlie created
Department Software Development created

Displaying employees:

Department: Software Development
Employee ID: 101
Employee Name: Alice
------------------
Employee ID: 102
Employee Name: Bob
------------------
Employee ID: 103
Employee Name: Charlie
------------------

Shared ownership counts:
Alice: 1
Bob: 1
Charlie: 1

Releasing Alice's shared_ptr...
Employee Alice destroyed

Department: Software Development
Employee is no longer available
Employee ID: 102
Employee Name: Bob
------------------
Employee ID: 103
Employee Name: Charlie
------------------

Bob and Charlie still exist independently.
Department Software Development destroyed

Department scope ended.
Employee ID: 102
Employee Name: Bob
Employee ID: 103
Employee Name: Charlie

Releasing remaining employees...
Employee Bob destroyed
Employee Charlie destroyed


-------------------------------------

A. What is Aggregation?
Aggregation is a relationship where one class uses or refers to objects belonging to 
another class, but does not own their lifetime.

In this example:
- Department maintains references to employees.
- Employees are created independently.
- Employees can exist even after the Department is destroyed.
- Destroying the Department does not destroy the Employees.

For example:
class Department {
private:
    std::vector<std::weak_ptr<Employee>> employees;
};

The Department knows about its Employees, but it does not control their lifetime.

--------------------------------------------------

B. Why use shared_ptr to create Employees?
std::shared_ptr<Employee> employee1 = std::make_shared<Employee>(101, "Alice");

The Employee is created independently of the Department.
The shared_ptr owns the Employee and automatically manages its lifetime.

The Employee can remain alive as long as at least one owning shared_ptr exists.


---------------------------------------------------
C. Why use weak_ptr inside Department?
std::vector<std::weak_ptr<Employee>> employees;

The Department needs to access Employee objects, but it should not become their owner.

If we used shared_ptr here, the Department would become another owner and increase the 
reference count.

Using weak_ptr means:
- It can refer to an Employee.
- It does not increase the shared ownership count.
- It does not keep the Employee alive.
- It can detect when the Employee has been destroyed.


---------------------------------------------------------
D. How does weak_ptr::lock() work?
A weak_ptr cannot directly access the object using ->.

We first need to call lock():
std::shared_ptr<Employee> employee = weakEmployee.lock();

There are two possible outcomes:
Case 1: Employee is alive
lock() returns a valid shared_ptr<Employee>. We can access the Employee safely.

Case 2: Employee is destroyed
lock() returns an empty shared_ptr. We cannot access the destroyed object.

That is why we check:
if (employee) {
    employee->display();
} else {
    std::cout << "Employee is no longer available\n";
}

Important: lock() temporarily creates a shared owner. 
The reference count increases while that local shared_ptr exists and decreases 
when it goes out of scope.

---------------------------------------------
What is the difference between expired() and lock()?
- expired() checks whether the managed object has already been destroyed.
- lock() attempts to obtain shared ownership safely.

*/