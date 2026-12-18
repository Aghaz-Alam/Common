/*
Problem 7: Employee Salary Management
File: 07_Employee_Salary_Encapsulation.cpp

Concepts: Encapsulation, Getters, Setters, Validation, Data Hiding.

Problem Statement

Create an Employee class that controls access to employee salary information.

Requirements
1. Declare employee ID, name, and salary as private members.
2. Implement getter and setter functions.
3. Allow salary updates only when the new salary is valid.
4. Prevent direct modification of private members.
5. Implement a function to calculate annual salary.
6. Display employee details using public member functions.
*/


#include <iostream>
#include <string>
using namespace std;

class Employee
{
private:
    // Private data members
    int employeeId;
    string name;
    double salary;

public:

    // Parameterized Constructor
    Employee(int id, string empName, double empSalary)
    {
        employeeId = id;
        name = empName;

        if (empSalary > 0)
        {
            salary = empSalary;
        }
        else
        {
            salary = 0;
        }
    }

    // Getter for Employee ID
    int getEmployeeId() const
    {
        return employeeId;
    }

    // Getter for Employee Name
    string getName() const
    {
        return name;
    }

    // Getter for Salary
    double getSalary() const
    {
        return salary;
    }

    // Setter for Employee Name
    void setName(string empName)
    {
        if (!empName.empty())
        {
            name = empName;
        }
        else
        {
            cout << "Invalid Employee Name!" << endl;
        }
    }

    // Setter for Salary with validation
    void setSalary(double newSalary)
    {
        if (newSalary <= 0)
        {
            cout << "Invalid Salary! Salary must be positive." << endl;
            return;
        }

        salary = newSalary;

        cout << "Salary Updated Successfully!" << endl;
    }

    // Function to calculate annual salary
    double calculateAnnualSalary() const
    {
        return salary * 12;
    }

    // Function to display employee details
    void displayDetails() const
    {
        cout << "\n===== Employee Details =====" << endl;
        cout << "Employee ID   : " << getEmployeeId() << endl;
        cout << "Employee Name : " << getName() << endl;
        cout << "Monthly Salary: " << getSalary() << endl;
        cout << "Annual Salary : " << calculateAnnualSalary() << endl;
    }
};

int main()
{
    // Creating Employee object
    Employee emp1(101, "Rahul", 35000);

    // Display initial employee details
    emp1.displayDetails();

    // Update employee salary
    cout << "\n===== Updating Salary =====" << endl;
    emp1.setSalary(45000);

    // Display updated employee details
    emp1.displayDetails();

    // Attempt invalid salary update
    cout << "\n===== Invalid Salary Update =====" << endl;
    emp1.setSalary(-5000);

    // Attempt to update salary with zero
    emp1.setSalary(0);

    // Update employee name
    cout << "\n===== Updating Employee Name =====" << endl;
    emp1.setName("Rahul Sharma");

    // Display final employee details
    emp1.displayDetails();

    // Access employee information using getters
    cout << "\n===== Accessing Through Getters =====" << endl;
    cout << "Employee ID: " << emp1.getEmployeeId() << endl;
    cout << "Name       : " << emp1.getName() << endl;
    cout << "Salary     : " << emp1.getSalary() << endl;

    return 0;
}
/*
Expected Output:
===== Employee Details =====
Employee ID   : 101
Employee Name : Rahul
Monthly Salary: 35000
Annual Salary : 420000

===== Updating Salary =====
Salary Updated Successfully!

===== Employee Details =====
Employee ID   : 101
Employee Name : Rahul
Monthly Salary: 45000
Annual Salary : 540000

===== Invalid Salary Update =====
Invalid Salary! Salary must be positive.
Invalid Salary! Salary must be positive.

===== Updating Employee Name =====

===== Employee Details =====
Employee ID   : 101
Employee Name : Rahul Sharma
Monthly Salary: 45000
Annual Salary : 540000

===== Accessing Through Getters =====
Employee ID: 101
Name       : Rahul Sharma
Salary     : 45000
*/