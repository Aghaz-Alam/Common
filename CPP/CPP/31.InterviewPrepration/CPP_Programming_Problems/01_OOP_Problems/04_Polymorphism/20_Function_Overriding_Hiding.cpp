/*
Problem 20: Function Overriding vs Function Hiding
File: 20_Function_Overriding_Hiding.cpp

Concepts: Function Overriding, Function Hiding, Virtual Functions, Scope Resolution Operator.

Problem Statement
Create a base class and derived class to demonstrate the difference between function overriding and function hiding.

Requirements
1. Create a base class Base with overloaded functions named display().
2. Create a derived class Derived with its own display() function.
3. Demonstrate how the derived function hides base-class overloads.
4. Use the scope resolution operator to access hidden base-class functions.
5. Demonstrate runtime overriding using a virtual function.
6. Compare the behavior of calls through base-class and derived-class objects.
*/

#include <iostream>

class Base {
  public:
    // Overloaded functions
    void display() {
        std::cout << "Base display()" << std::endl;
    }

    void display(int a) {
        std::cout << "Base display(int): " << a << std::endl;
    }

    void display(double b) {
        std::cout << "Base display(double): " << b << std::endl;
    }

    // Virtual function
    virtual void show() {
        std::cout << "Base show()" << std::endl;
    }

    virtual ~Base() = default;
};

class Derived : public Base {
  public:
    // Function hiding
    void display() {
        std::cout << "Derived display()" << std::endl;
    }

    // Function overriding
    void show() override {
        std::cout << "Derived show()" << std::endl;
    }
};

int main() {
    Base b;
    Derived d;

    std::cout << "--- Function Hiding ---" << std::endl;

    d.display();

    // Access hidden base-class functions
    d.Base::display(10);
    d.Base::display(20.5);

    std::cout << "\n--- Function Overriding ---" << std::endl;

    Base* ptr = &d;

    b.show();
    d.show();
    ptr->show();

    std::cout << "\n--- Base-Class and Derived-Class Calls ---" << std::endl;

    b.display();
    d.display();

    return 0;
}
/*
Expected Output:
--- Function Hiding ---
Derived display()
Base display(int): 10
Base display(double): 20.5

--- Function Overriding ---
Base show()
Derived show()
Derived show()

--- Base-Class and Derived-Class Calls ---
Base display()
Derived display()
*/
