/*
Problem 4: Copy Constructor — Student Records
File: 04_Copy_Constructor_Student.cpp

Concepts: Copy Constructor, Shallow Copy, Deep Copy, Object Initialization.

Problem Statement
Create a Student class that demonstrates copy construction.

Requirements
1. Declare private members for student name, roll number, and marks.
2. Implement a parameterized constructor.
3. Implement a copy constructor.
4. Create one object and initialize another object using the first object.
5. Display both objects' details.
6. Demonstrate how copying works when the class contains dynamically allocated memory.
*/


#include <iostream>
#include <string>
using namespace std;

class Student{
 private:
    string name;
    int rollNumber;
    double* marks;

  public:

    // Parameterized Constructor
    Student(string studentName, int roll, double studentMarks){
        name = studentName;
        rollNumber = roll;

        // Dynamic memory allocation
        marks = new double(studentMarks);
    }

    // Copy Constructor - Deep Copy
    Student(const Student& other){
        name = other.name;
        rollNumber = other.rollNumber;

        // Allocate separate memory and copy the value
        marks = new double(*other.marks);
    }

    // Function to display student details
    void displayDetails() const{
        cout << "Name        : " << name << endl;
        cout << "Roll Number : " << rollNumber << endl;
        cout << "Marks       : " << *marks << endl;
    }

    // Function to modify marks
    void updateMarks(double newMarks){
        *marks = newMarks;
    }

    // Destructor
    ~Student(){
        delete marks;
        cout << "Memory released for " << name << endl;
    }
};

int main(){
    // Creating the original object
    Student student1("Rahul", 101, 85.5);

    // Copy constructing another object
    Student student2 = student1;

    cout << "===== Original Student =====" << endl;
    student1.displayDetails();

    cout << "\n===== Copied Student =====" << endl;
    student2.displayDetails();

    // Modify marks of the copied object
    student2.updateMarks(95.5);

    cout << "\n===== After Modifying Copied Student =====" << endl;

    cout << "Original Student:" << endl;
    student1.displayDetails();

    cout << "\nCopied Student:" << endl;
    student2.displayDetails();

    return 0;
}
/*
Expected Output:
===== Original Student =====
Name        : Rahul
Roll Number : 101
Marks       : 85.5

===== Copied Student =====
Name        : Rahul
Roll Number : 101
Marks       : 85.5

===== After Modifying Copied Student =====
Original Student:
Name        : Rahul
Roll Number : 101
Marks       : 85.5

Copied Student:
Name        : Rahul
Roll Number : 101
Marks       : 95.5
Memory released for Rahul   
Memory released for Rahul 



Why do we use const Student& other?
Student(const Student& other)
- Student&: Passes the existing object by reference, avoiding another object copy.
- const: Prevents modification of the original object through other.
- other: Refers to the object being copied.
*/