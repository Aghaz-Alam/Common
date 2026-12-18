/*
Problem 27: this Pointer — Employee Update
File: 27_This_Pointer_Employee.cpp

Concepts: this Pointer, Member Access, Name Shadowing, Method Chaining.

Problem Statement
Create an Employee class that demonstrates the use of the this pointer.

Requirements
1. Declare private members employeeId, name, and salary.
2. Use constructor parameters with the same names as the class members.
3. Use this-> to distinguish class members from local parameters.
4. Implement setter functions that return *this.
5. Chain multiple setter calls.
6. Display the updated employee information.
*/

#include <iostream>
#include <string>

class Employee {
  private:
    int employeeId;
    std::string name;
    double salary;

  public:
    // Parameterized constructor
    Employee(int employeeId, std::string name, double salary) {
        this->employeeId = employeeId;
        this->name = name;
        this->salary = salary;
    }

    // Setter functions returning *this
    Employee& setEmployeeId(int employeeId) {
        this->employeeId = employeeId;
        return *this;
    }

    Employee& setName(std::string name) {
        this->name = name;
        return *this;
    }

    Employee& setSalary(double salary) {
        this->salary = salary;
        return *this;
    }

    // Display employee details
    void display() const {
        std::cout << "Employee ID: " << employeeId << std::endl;
        std::cout << "Employee Name: " << name << std::endl;
        std::cout << "Employee Salary: Rs. " << salary << std::endl;
    }
};

int main() {
    // Create Employee object
    Employee emp(101, "Rahul", 30000);

    std::cout << "--- Original Employee Details ---" << std::endl;
    emp.display();

    // Update employee details using method chaining
    emp.setEmployeeId(102).setName("Amit").setSalary(45000);

    std::cout << "\n--- Updated Employee Details ---" << std::endl;
    emp.display();

    return 0;
}
/*
Expected Output:
--- Original Employee Details ---
Employee ID: 101
Employee Name: Rahul
Employee Salary: Rs. 30000

--- Updated Employee Details ---
Employee ID: 102
Employee Name: Amit
Employee Salary: Rs. 45000
*/