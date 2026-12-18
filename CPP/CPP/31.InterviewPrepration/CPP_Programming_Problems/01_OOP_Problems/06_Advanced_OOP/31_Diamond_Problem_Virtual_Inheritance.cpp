/*
Problem 31: Diamond Problem — Virtual Inheritance
File: 31_Diamond_Problem_Virtual_Inheritance.cpp

Concepts: Multiple Inheritance, Diamond Problem, Virtual Base Classes, Ambiguity Resolution.

Problem Statement
Create a class hierarchy that demonstrates the diamond problem.

Requirements
1. Create a base class Person.
2. Derive Student and Employee from Person.
3. Create a derived class TeachingAssistant that inherits from both Student and Employee.
4. Demonstrate ambiguity when accessing the base-class members.
5. Resolve the ambiguity using virtual inheritance.
6. Verify that only one shared Person object exists.
*/


/*
Problem 31: Diamond Problem — Virtual Inheritance
File: 31_Diamond_Problem_Virtual_Inheritance.cpp

Concepts: Multiple Inheritance, Diamond Problem, Virtual Base Classes.
*/

#include <iostream>
#include <string>

class Person {
  public:
    std::string name;

    Person(std::string name) : name(name) {
        std::cout << "Person Constructor Called" << std::endl;
    }

    void display() const {
        std::cout << "Person Name: " << name << std::endl;
    }

    ~Person() {
        std::cout << "Person Destructor Called" << std::endl;
    }
};

class Student : virtual public Person {
  public:
    Student(std::string name) : Person(name) {
        std::cout << "Student Constructor Called" << std::endl;
    }

    ~Student() {
        std::cout << "Student Destructor Called" << std::endl;
    }
};

class Employee : virtual public Person {
  public:
    Employee(std::string name) : Person(name) {
        std::cout << "Employee Constructor Called" << std::endl;
    }

    ~Employee() {
        std::cout << "Employee Destructor Called" << std::endl;
    }
};

class TeachingAssistant : public Student, public Employee {
  public:
    TeachingAssistant(std::string name) : Person(name), Student(name), Employee(name) {
        std::cout << "TeachingAssistant Constructor Called" << std::endl;
    }

    void displayDetails() const {
        display();
    }

    ~TeachingAssistant() {
        std::cout << "TeachingAssistant Destructor Called" << std::endl;
    }
};

int main() {
    TeachingAssistant assistant("Rahul");

    std::cout << "\n--- Teaching Assistant Details ---" << std::endl;

    assistant.displayDetails();

    std::cout << "\n--- Verifying Shared Person Object ---" << std::endl;

    Person* personFromStudent = static_cast<Student*>(&assistant);

    Person* personFromEmployee = static_cast<Employee*>(&assistant);

    if (personFromStudent == personFromEmployee) {
        std::cout << "Both paths point to the same Person object."<< std::endl;
    }

    return 0;
}
