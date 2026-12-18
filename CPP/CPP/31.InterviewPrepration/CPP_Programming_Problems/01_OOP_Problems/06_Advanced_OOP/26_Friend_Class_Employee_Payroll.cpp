/*
Problem 26: Friend Class — Employee and Payroll
File: 26_Friend_Class_Employee_Payroll.cpp

Concepts: Friend Classes, Private Member Access, Class Relationships.

Problem Statement
Create an Employee and Payroll class that demonstrates a friend class.

Requirements
1. Create an Employee class with private salary information.
2. Declare Payroll as a friend class of Employee.
3. Implement functions in Payroll to calculate gross salary and deductions.
4. Access the employee's private salary information through the friend class.
5. Display the payroll details.
*/

#include <iostream>
class Payroll;

class Employee {
  private:
    double basicSalary;
    double hra;
    double da;

  public:
    // Parameterized constructor
    Employee(double basic, double h, double d): basicSalary(basic), hra(h), da(d) {}

    // Declare Payroll as a friend class
    friend class Payroll;
};

class Payroll {
  public:
    // Calculate gross salary
    double calculateGrossSalary(const Employee& emp) {
        return emp.basicSalary + emp.hra + emp.da;
    }

    // Calculate deductions (10% of basic salary)
    double calculateDeductions(const Employee& emp) {
        return emp.basicSalary * 0.10;
    }

    // Display payroll details
    void displayPayroll(const Employee& emp) {
        double gross = calculateGrossSalary(emp);
        double deductions = calculateDeductions(emp);

        std::cout << "Basic Salary: Rs. " << emp.basicSalary << std::endl;
        std::cout << "HRA: Rs. " << emp.hra << std::endl;
        std::cout << "DA: Rs. " << emp.da << std::endl;
        std::cout << "Gross Salary: Rs. " << gross << std::endl;
        std::cout << "Deductions: Rs. " << deductions << std::endl;
        std::cout << "Net Salary: Rs. " << gross - deductions << std::endl;
    }
};

int main() {
    // Create Employee object
    Employee emp(30000, 10000, 5000);

    // Create Payroll object
    Payroll payroll;

    // Display payroll details
    payroll.displayPayroll(emp);

    return 0;
}
/*
Expected Output:
Basic Salary: Rs. 30000
HRA: Rs. 10000
DA: Rs. 5000
Gross Salary: Rs. 45000
Deductions: Rs. 3000
Net Salary: Rs. 42000


hra	(House Rent Allowance)	Allowance provided for accommodation
da	(Dearness Allowance)	Allowance provided to compensate for inflation
*/