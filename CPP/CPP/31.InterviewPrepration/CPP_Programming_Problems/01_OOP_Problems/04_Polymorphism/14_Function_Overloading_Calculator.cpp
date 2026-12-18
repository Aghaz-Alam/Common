/*
Problem 14: Function Overloading — Calculator
File: 14_Function_Overloading_Calculator.cpp

Concepts: Compile-Time Polymorphism, Function Overloading, Parameter Lists.

Problem Statement
Create a Calculator class that demonstrates function overloading.

Requirements
1. Implement an overloaded add() function for two integers.
2. Implement another add() function for three integers.
3. Implement another add() function for two floating-point values.
4. Implement overloaded multiply() functions.
5. Demonstrate how the compiler selects the appropriate function based on the arguments.
*/


#include <iostream>
using namespace std;

class Calculator {
  public:

    // Addition of two integers
    int add(int a, int b) {
        return a + b;
    }

    // Addition of three integers
    int add(int a, int b, int c) {
        return a + b + c;
    }

    // Addition of two floating-point values
    double add(double a, double b) {
        return a + b;
    }

    // Multiplication of two integers
    int multiply(int a, int b) {
        return a * b;
    }

    // Multiplication of three integers
    int multiply(int a, int b, int c) {
        return a * b * c;
    }

    // Multiplication of two floating-point values
    double multiply(double a, double b) {
        return a * b;
    }
};

int main() {
    Calculator calc;

    cout << "===== FUNCTION OVERLOADING: ADDITION =====" << endl;

    int sum1 = calc.add(10, 20);
    cout << "Addition of two integers: " << sum1 << endl;

    int sum2 = calc.add(10, 20, 30);
    cout << "Addition of three integers: " << sum2 << endl;

    double sum3 = calc.add(10.5, 20.5);
    cout << "Addition of two floating-point values: "<< sum3 << endl;
         
    cout << "\n===== FUNCTION OVERLOADING: MULTIPLICATION ====="<< endl;

    int product1 = calc.multiply(5, 4);
    cout << "Multiplication of two integers: "<< product1 << endl;

    int product2 = calc.multiply(2, 3, 4);
    cout << "Multiplication of three integers: "<< product2 << endl;

    double product3 = calc.multiply(2.5, 4.0);
    cout << "Multiplication of two floating-point values: "<< product3 << endl;

    return 0;
}
/*
Example Output:
===== FUNCTION OVERLOADING: ADDITION =====
Addition of two integers: 30
Addition of three integers: 60
Addition of two floating-point values: 31

===== FUNCTION OVERLOADING: MULTIPLICATION =====
Multiplication of two integers: 20
Multiplication of three integers: 24
Multiplication of two floating-point values: 10


-----------------------------------------------------------
What is function overloading?
Function overloading means defining multiple functions with the same name 
but different parameter lists within the same scope.

-----------------------------------------------------------
Important rules of function overloading
Functions can be overloaded by changing:
1. Number of parameters.
2. Data types of parameters.
3. Order of parameter types.

For example:
void display(int a, double b);
void display(double a, int b);

These are valid overloaded functions because their parameter types and order differ.


-----------------------------------------------------------
Can we overload functions only by changing the return type?
No. The following is invalid:
int add(int a, int b);
double add(int a, int b);  // Compilation error


The parameter lists are identical. 
Changing only the return type does not create a valid overload.

-----------------------------------------------------------

Why is function overloading called compile-time polymorphism?
Polymorphism means one name can represent different behaviors.

Here, the same function name add() performs different operations depending on 
the arguments.

The compiler determines the appropriate function during compilation. 
Therefore, function overloading is called compile-time polymorphism or static polymorphism.

Importance of function overloading:
Function overloading improves code readability because we can use one meaningful 
function name for similar operations instead of creating separate names such as 
addTwoIntegers(), addThreeIntegers(), and addTwoDoubles().
*/