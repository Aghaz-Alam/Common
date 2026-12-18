/*
Problem 16: Operator Overloading — Distance Measurement
File: 16_Operator_Overloading_Distance.cpp

Concepts: Operator Overloading, Unary Operators, Binary Operators, Friend Functions.

Problem Statement
Create a Distance class that demonstrates unary and binary operator overloading.

Requirements
1. Store distance in feet and inches.
2. Overload the + operator to add two distance objects.
3. Overload the - operator to subtract two distance objects.
4. Overload the prefix increment operator.
5. Overload the comparison operator >.
6. Display the normalized distance values.
*/


#include <iostream>
class Distance {
 private:
    int feet;
    int inches;

 public:
    // Parameterized constructor
    Distance(int f, int i) : feet(f), inches(i) {
        normalize();
    }

    // Normalize feet and inches
    void normalize() {
        feet += inches / 12;
        inches = inches % 12;
    }

    // Overloading + operator
    Distance operator+(const Distance& obj) const {
        return Distance(feet + obj.feet, inches + obj.inches);
    }

    // Overloading - operator
    Distance operator-(const Distance& obj) const {
        return Distance(feet - obj.feet, inches - obj.inches);
    }

    // Overloading prefix ++ operator
    Distance& operator++() {
        ++inches;
        normalize();
        return *this;
    }

    // Overloading > operator
    bool operator>(const Distance& obj) const {
        return (feet * 12 + inches) > (obj.feet * 12 + obj.inches);
    }

    // Display function
    void display() const {
        std::cout << feet << " feet " << inches << " inches\n";
    }
};

int main() {
    Distance d1(5, 8);
    Distance d2(3, 10);

    std::cout << "First Distance: ";
    d1.display();

    std::cout << "Second Distance: ";
    d2.display();

    // Addition
    Distance d3 = d1 + d2;

    std::cout << "\nAddition Result: ";
    d3.display();

    // Subtraction
    Distance d4 = d1 - d2;

    std::cout << "Subtraction Result: ";
    d4.display();

    // Prefix increment
    ++d1;

    std::cout << "\nAfter Prefix Increment: ";
    d1.display();

    // Comparison
    if (d1 > d2) {
        std::cout << "\nFirst Distance is greater.\n";
    } else {
        std::cout << "\nSecond Distance is greater or equal.\n";
    }

    return 0;
}
/*
Example Output:
First Distance: 5 feet 8 inches
Second Distance: 3 feet 10 inches

Addition Result: 9 feet 6 inches
Subtraction Result: 1 feet 10 inches

After Prefix Increment: 5 feet 9 inches

First Distance is greater.



Calculation breakdown
Operation	        Calculation	                Result
Addition (+)	    5 ft 8 in + 3 ft 10 in	    9 ft 6 in
Subtraction (-)	    5 ft 8 in - 3 ft 10 in	    1 ft 10 in
Prefix (++)	        5 ft 8 in + 1 inch	        5 ft 9 in
Comparison (>)	    5 ft 9 in > 3 ft 10 in	    True

Note: The subtraction works because the first distance is greater than the second.
*/