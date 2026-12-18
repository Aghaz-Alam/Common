/*
Problem 9: Employee Hierarchy — Single Inheritance
File: 09_Single_Inheritance_Employee.cpp

Concepts: Single Inheritance, Base Class, Derived Class, Code Reusability.

Problem Statement
Create an employee hierarchy using single inheritance.

Requirements
1. Create a base class named Employee.
2. Store employee ID, name, and basic salary in the base class.
3. Create a derived class named Manager.
4. Add department and bonus details in the derived class.
5. Implement a function to calculate the manager's total salary.
6. Display both base-class and derived-class information.
*/


#include <iostream>
#include <string>
using namespace std;

// Base Class
class Employee
{
protected:
    int employeeId;
    string name;
    double basicSalary;

public:

    // Parameterized Constructor
    Employee(int id, string empName, double salary)
    {
        employeeId = id;
        name = empName;
        basicSalary = salary;
    }

    // Function to display employee details
    void displayEmployeeDetails() const
    {
        cout << "Employee ID   : " << employeeId << endl;
        cout << "Employee Name : " << name << endl;
        cout << "Basic Salary  : " << basicSalary << endl;
    }
};

// Derived Class
class Manager : public Employee
{
private:
    string department;
    double bonus;

public:

    // Parameterized Constructor
    Manager(int id, string empName, double salary,
            string dept, double managerBonus)
        : Employee(id, empName, salary)
    {
        department = dept;
        bonus = managerBonus;
    }

    // Function to calculate total salary
    double calculateTotalSalary() const
    {
        return basicSalary + bonus;
    }

    // Function to display manager details
    void displayManagerDetails() const
    {
        cout << "\n===== Manager Details =====" << endl;

        // Accessing base class function
        displayEmployeeDetails();

        // Displaying derived class members
        cout << "Department    : " << department << endl;
        cout << "Bonus         : " << bonus << endl;
        cout << "Total Salary  : " << calculateTotalSalary() << endl;
    }
};

int main()
{
    // Creating Manager object
    Manager manager1(101, "Rahul", 60000, "Software Development", 15000);

    // Display manager information
    manager1.displayManagerDetails();

    return 0;
}
/*
===== Manager Details =====
Employee ID   : 101
Employee Name : Rahul
Basic Salary  : 60000
Department    : Software Development
Bonus         : 15000
Total Salary  : 75000
*/