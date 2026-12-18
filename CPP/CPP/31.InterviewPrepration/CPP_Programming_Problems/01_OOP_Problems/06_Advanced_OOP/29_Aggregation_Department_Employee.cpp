/*
Problem 29: Aggregation — Department and Employees
File: 29_Aggregation_Department_Employee.cpp

Concepts: Aggregation, Has-A Relationship, Object Association, Independent Lifetimes.

Problem Statement
Create a Department class that maintains references to employee objects using aggregation.

Requirements
1. Create an Employee class containing employee details.
2. Create a Department class that maintains references or pointers to employees.
3. Allow employees to exist independently of the department.
4. Add and display employees belonging to a department.
5. Demonstrate that destroying a department does not destroy the employee objects.
6. Ensure the department does not claim ownership of the employee objects.
*/

#include <iostream>
#include <string>
#include <vector>

class Employee {
  private:
    int employeeId;
    std::string name;

  public:
    // Parameterized constructor
    Employee(int employeeId, std::string name):employeeId(employeeId), name(name) {
        std::cout << "Employee Constructor Called: " << name << std::endl;
    }

    // Display employee details
    void display() const {
        std::cout << "Employee ID: " << employeeId << std::endl;
        std::cout << "Employee Name: " << name << std::endl;
    }

    // Destructor
    ~Employee() {
        std::cout << "Employee Destructor Called: " << name << std::endl;
    }
};

class Department {
  private:
    std::string departmentName;
    std::vector<Employee*> employees;

  public:
    // Parameterized constructor
    Department(std::string departmentName):departmentName(departmentName) {
        std::cout << "Department Constructor Called" << std::endl;
    }

    // Add employee
    void addEmployee(Employee* employee) {
        employees.push_back(employee);
    }

    // Display department and employees
    void display() const {
        std::cout << "\nDepartment: " << departmentName << std::endl;

        for (const auto& employee : employees) {
            employee->display();
            std::cout << std::endl;
        }
    }

    // Destructor
    ~Department() {
        std::cout << "Department Destructor Called" << std::endl;
    }
};

int main() {
    // Employees exist independently
    Employee emp1(101, "Rahul");
    Employee emp2(102, "Amit");

    {
        // Create Department object
        Department dept("Software Development");

        // Add existing employees to the department
        dept.addEmployee(&emp1);
        dept.addEmployee(&emp2);

        // Display department details
        dept.display();

        std::cout << "\n--- Leaving Department Scope ---" << std::endl;
    }

    std::cout << "\n--- Employees Still Exist ---" << std::endl;

    emp1.display();
    emp2.display();

    return 0;
}
/*
Expected Output:
Employee Constructor Called: Rahul
Employee Constructor Called: Amit
Department Constructor Called

Department: Software Development
Employee ID: 101
Employee Name: Rahul

Employee ID: 102
Employee Name: Amit


--- Leaving Department Scope ---
Department Destructor Called

--- Employees Still Exist ---
Employee ID: 101
Employee Name: Rahul
Employee ID: 102
Employee Name: Amit
Employee Destructor Called: Amit
Employee Destructor Called: Rahul
*/