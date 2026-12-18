/*
Problem 13: Access Specifiers in Inheritance
File: 13_Access_Specifiers_Inheritance.cpp

Concepts: Public Inheritance, Protected Inheritance, Private Inheritance, Access Control.

Problem Statement

Create a program demonstrating how access specifiers affect inheritance.

Requirements
1. Create a base class Person containing public, protected, and private members.
2. Create three derived classes using public, protected, and private inheritance respectively.
3. Demonstrate which base-class members are accessible inside each derived class.
4. Demonstrate which inherited members are accessible through derived-class objects.
5. Explain why private base-class members cannot be accessed directly by derived classes.
*/


#include <iostream>
#include <string>
using namespace std;

// Base class
class Person {
public:
    string name;

protected:
    int age;

private:
    double salary;

public:
    Person(string personName, int personAge, double personSalary)
        : name(personName), age(personAge), salary(personSalary) {
    }

    void displayPrivateMember() const {
        cout << "Salary: " << salary << endl;
    }
};

// 1. Public Inheritance
class PublicEmployee : public Person {
public:
    PublicEmployee(string n, int a, double s)
        : Person(n, a, s) {
    }

    void displayDetails() const {
        cout << "\n--- Public Inheritance ---" << endl;

        // Public base-class member: accessible
        cout << "Name: " << name << endl;

        // Protected base-class member: accessible
        cout << "Age: " << age << endl;

        // Private base-class member: NOT directly accessible
        // cout << "Salary: " << salary << endl;
    }
};

// 2. Protected Inheritance
class ProtectedEmployee : protected Person {
public:
    ProtectedEmployee(string n, int a, double s)
        : Person(n, a, s) {
    }

    void displayDetails() const {
        cout << "\n--- Protected Inheritance ---" << endl;

        // Public base-class member becomes protected
        cout << "Name: " << name << endl;

        // Protected base-class member remains protected
        cout << "Age: " << age << endl;

        // Private base-class member: NOT directly accessible
        // cout << "Salary: " << salary << endl;
    }
};

// 3. Private Inheritance
class PrivateEmployee : private Person {
public:
    PrivateEmployee(string n, int a, double s)
        : Person(n, a, s) {
    }

    void displayDetails() const {
        cout << "\n--- Private Inheritance ---" << endl;

        // Public base-class member becomes private
        // inside this derived class, but is accessible here
        cout << "Name: " << name << endl;

        // Protected base-class member becomes private
        // inside this derived class, but is accessible here
        cout << "Age: " << age << endl;

        // Private base-class member: NOT directly accessible
        // cout << "Salary: " << salary << endl;
    }
};

int main() {
    PublicEmployee publicEmp("Rahul", 30, 50000);
    ProtectedEmployee protectedEmp("Priya", 28, 60000);
    PrivateEmployee privateEmp("Amit", 32, 70000);

    publicEmp.displayDetails();
    protectedEmp.displayDetails();
    privateEmp.displayDetails();

    cout << "\n--- Access Through Objects ---" << endl;

    // Public inheritance:
    // Base public member remains public.
    cout << "Public Employee Name: "
         << publicEmp.name << endl;

    // Base protected member cannot be accessed through object.
    // cout << publicEmp.age << endl;

    // Protected inheritance:
    // Base public member becomes protected.
    // cout << protectedEmp.name << endl;

    // Private inheritance:
    // Base public member becomes private.
    // cout << privateEmp.name << endl;

    cout << "\n--- Accessing Private Base Member Through Public Function ---"
         << endl;

    // Public member function of Person can access salary.
    publicEmp.displayPrivateMember();

    return 0;
}
/*
Output:
--- Public Inheritance ---
Name: Rahul
Age: 30

--- Protected Inheritance ---
Name: Priya
Age: 28

--- Private Inheritance ---
Name: Amit
Age: 32

--- Access Through Objects ---
Public Employee Name: Rahul

--- Accessing Private Base Member Through Public Function ---
Salary: 50000
*/