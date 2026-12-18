/*
Problem 15: Operator Overloading — Complex Numbers
File: 15_Operator_Overloading_Complex.cpp

Concepts: Operator Overloading, Member Functions, operator+, Object Operations.

Problem Statement
Create a Complex class that supports addition of complex numbers using operator overloading.

Requirements
1. Declare real and imaginary parts as private members.
2. Implement a parameterized constructor.
3. Overload the + operator.
4. Add two complex-number objects.
5. Store the result in another object.
6. Display the resulting complex number.
*/


#include <iostream>
class Complex {
  private:
    int real;
    int imaginary;

  public:
    // Parameterized constructor
    Complex(int r, int i): real(r), imaginary(i) {}

    // Overloading + operator using a member function
    Complex operator+(const Complex& obj) const {
        return Complex(real + obj.real, imaginary + obj.imaginary);
    }

    // Display function
    void display() const {
        std::cout << real << " + "<< imaginary << "i" << std::endl;
    }
};

int main() {
    Complex c1(10, 20);
    Complex c2(30, 40);

    Complex c3 = c1 + c2;

    std::cout << "First Complex Number: ";
    c1.display();

    std::cout << "Second Complex Number: ";
    c2.display();

    std::cout << "Addition Result: ";
    c3.display();

    return 0;
}
/*
Expected Output:
First Complex Number: 10 + 20i
Second Complex Number: 30 + 40i

Result of Complex Number Addition: 40 + 60i
-----------------------------------------------------------
What is operator overloading?
Operator overloading allows you to redefine the way operators work for 
user-defined types (like classes).
-----------------------------------------------------------
Can we overload all C++ operators?
No. Some operators, such as ::, ., .*, and ?:, cannot be overloaded.

-----------------------------------------------------------
What is the difference between member function and non-member function operator overloading?
1. Member Function Operator Overloading:
   - The operator is overloaded as a member function of the class.
   - The left-hand operand must be an object of the class.
2. Non-Member Function Operator Overloading:
   - The operator is overloaded as a non-member function (usually a friend function).
   - The left-hand operand can be of any type, not necessarily an object of the class.
-----------------------------------------------------------

Can we overload the + operator using a normal member function?
Yes. We can overload it as a member function or as a non-member function 
(often a friend function).

-----------------------------------------------------------
What is the difference between operator overloading and function overloading?
1. Operator Overloading:
   - It allows you to redefine the behavior of operators for user-defined types.
   - It is specifically for operators like +, -, *, etc.
2. Function Overloading:
   - It allows you to define multiple functions with the same name but different parameter lists.
   - It is not limited to operators and can be applied to any function.
----------------------------------------------------------- 
Why are we using const Complex& other instead of passing the object by value?
Passing by reference avoids creating an unnecessary copy of the second object. 
The const ensures that the function cannot modify it.

------------------------------------------------------------
What is the purpose of the const keyword at the end of the operator+ function?
The const keyword at the end of the operator+ function indicates that this member 
function does not modify the state of the object it is called on. 

It ensures that the function can be called on const objects and helps maintain 
const-correctness in the code.

-------------------------------------------------------------
Importance of operator overloading in C++:
Operator overloading allows objects of user-defined classes to work with 
familiar operators such as +, -, *, and ==, making code easier to read and use.

*/