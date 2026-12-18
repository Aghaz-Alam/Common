/*
Problem 24: Static Data Members — Employee Counter
File: 24_Static_Members_Employee.cpp

Concepts: Static Data Members, Static Member Functions, Shared Class Data.

Problem Statement
Create an Employee class that tracks the total number of employee objects created.

Requirements
1. Declare a static data member employeeCount.
2. Increment the count whenever an employee object is created.
3. Implement a static member function to retrieve the count.
4. Create multiple employee objects.
5. Display the total number of employees.
6. Demonstrate that the static member is shared across all objects.
*/

#include <iostream>

class Employee {
  private:
    // Static data member
    static int employeeCount;

  public:
    // Constructor
    Employee() {
        ++employeeCount;
    }

    // Static member function
    static int getEmployeeCount() {
        return employeeCount;
    }
};

// Initialize static data member outside the class
int Employee::employeeCount = 0;

int main() {
    // Creating employee objects
    Employee e1;
    Employee e2;
    Employee e3;

    // Display employee count
    std::cout << "Total Employees: "<< Employee::getEmployeeCount() << std::endl;

    // Creating another employee
    Employee e4;

    std::cout << "Total Employees: "<< Employee::getEmployeeCount() << std::endl;

    return 0;
}
/*
Expected Output:
Total Employees: 3
Total Employees: 4
*/