/*
Problem 2: Employee Management — Object Initialization
File: 02_Employee_Management.cpp

Concepts: Classes, Objects, Default Constructor, Parameterized Constructor, Member Functions, Encapsulation.

Problem Statement
Create an Employee class to manage employee information.

Requirements
1. Declare private members employeeId, name, and salary.
2. Initialize employee details using a parameterized constructor.
3. Create multiple employee objects.
4. Implement a function to display employee details.
5. Implement a function to calculate annual salary.
6. Demonstrate how different objects maintain their own data.
*/


#include <iostream>
#include <string>
using namespace std;
class Employee{
  private:
    int employeeId;
    string name;
    double salary;

  public:
    // Default Constructor
    Employee(){
        employeeId = 0;
        name = "Not Assigned";
        salary = 0.0;
    }

    // Parameterized Constructor
    Employee(int id, string empName, double empSalary){
        employeeId = id;
        name = empName;
        salary = empSalary;
    }

    // Member function to display employee details
    void displayDetails() const{
        cout << "Employee ID : " << employeeId << endl;
        cout << "Name        : " << name << endl;
        cout << "Monthly Salary: " << salary << endl;
        cout << "Annual Salary : " << calculateAnnualSalary() << endl;
    }

    // Member function to calculate annual salary
    double calculateAnnualSalary() const{
        return salary * 12;
    }
};

int main(){
    // Creating objects using the parameterized constructor
    Employee emp1(101, "Rahul", 35000);
    Employee emp2(102, "Priya", 45000);
    Employee emp3(103, "Amit", 50000);

    // Creating an object using the default constructor
    Employee emp4;

    cout << "===== Employee 1 =====" << endl;
    emp1.displayDetails();

    cout << "\n===== Employee 2 =====" << endl;
    emp2.displayDetails();

    cout << "\n===== Employee 3 =====" << endl;
    emp3.displayDetails();

    cout << "\n===== Employee 4 =====" << endl;
    emp4.displayDetails();

    return 0;
}
/*
Expected Output:
===== Employee 1 =====
Employee ID : 101
Name        : Rahul
Monthly Salary: 35000
Annual Salary : 420000 

===== Employee 2 =====
Employee ID : 102
Name        : Priya
Monthly Salary: 45000
Annual Salary : 540000

===== Employee 3 =====
Employee ID : 103
Name        : Amit
Monthly Salary: 50000
Annual Salary : 600000

===== Employee 4 =====
Employee ID : 0
Name        : Not Assigned
Monthly Salary: 0
Annual Salary : 0   
*/