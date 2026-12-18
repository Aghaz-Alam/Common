/*
Problem 1: Constructor Overloading — Rectangle Class
File: 01_Constructor_Overloading.cpp
Concepts: Classes, Objects, Constructors, Constructor Overloading, Initialization Lists, Encapsulation.

Problem Statement
Create a class named Rectangle that demonstrates constructor overloading.

Requirements
1. Declare private data members length and breadth.
2. Implement a default constructor that initializes both values to zero.
3. Implement a parameterized constructor that accepts one value and creates a square.
4. Implement another parameterized constructor that accepts length and breadth.
5. Implement member functions to calculate area and perimeter.
6. Display the dimensions, area, and perimeter of each object.

Problem 1: Constructor overloading
Create a Rectangle class.
Implement:
1. Default constructor (length = 0, breadth = 0).
2. One-parameter constructor (square).
3. Two-parameter constructor (rectangle).
->Implement functions to calculate area and perimeter.

Example:
Rectangle r1;
Rectangle r2(5);
Rectangle r3(10, 20);

What happens when each constructor is called?

*/
//Starter Code
#include <iostream>
using namespace std;
class Rectangle{
   private:
    int length;
    int breadth;

   public:
    // Implement default constructor
    Rectangle();

    // Implement one-parameter constructor
    Rectangle(int side);

    // Implement two-parameter constructor
    Rectangle(int len, int bre);

    // Implement calculateArea()
    int calculateArea();

    // Implement calculatePerimeter()
    int calculatePerimeter();

    // Implement display()
    void display();
};
Rectangle::Rectangle() : length(0), breadth(0) {}
Rectangle::Rectangle(int side) : length(side), breadth(side) {}
Rectangle::Rectangle(int len, int bre) : length(len), breadth(bre) {}
int Rectangle::calculateArea() {
    return length * breadth;
}
int Rectangle::calculatePerimeter() {
    return 2 * (length + breadth);
}
void Rectangle::display() {
    cout << "Length: " << length << endl;
    cout << "Breadth: " << breadth << endl;
    cout << "Area: " << calculateArea() << endl;
    cout << "Perimeter: " << calculatePerimeter() << endl;
}   
int main(){
    Rectangle r1;
    Rectangle r2(5);
    Rectangle r3(10, 20);
    
    std::cout << "--- Rectangle 1 ---\n";
    r1.display();

    std::cout << "\n--- Rectangle 2 ---\n";
    r2.display();

    std::cout << "\n--- Rectangle 3 ---\n";
    r3.display();

    return 0;
}
/*
Expected Output

--- Rectangle 1:---
Length: 0
Breadth: 0
Area: 0
Perimeter: 0

--- Rectangle 2 ---
Length: 5
Breadth: 5
Area: 25
Perimeter: 20

--- Rectangle 3 ---
Length: 10
Breadth: 20
Area: 200
Perimeter: 60


Interview Discussion
- What is constructor overloading?
Ans: Constructor overloading is a feature in C++ that allows a class to have multiple 
constructors with different parameter lists. 
This enables the creation of objects in different ways, depending on the provided arguments.

- How does the compiler decide which constructor to call?
Ans: The compiler decides which constructor to call based on the number and types of arguments 
provided during object creation.

- What happens when `Rectangle r1;` is created?
Ans: The default constructor is called, initializing the length and breadth to 0.

- Can we have multiple constructors with the same number of parameters?
Ans: Yes, as long as the types of the parameters are different, allowing for different ways 
to initialize the object.

*/
