/*
Problem 35: Move Semantics — Resource Ownership
File: 35_Move_Semantics_Buffer.cpp

Concepts: Move Constructor, Move Assignment Operator, std::move, Resource Ownership, Rule of Five.

Problem Statement
Create a Buffer class that demonstrates move semantics.

Requirements
1. Allocate dynamic memory in the constructor.
2. Implement a copy constructor.
3. Implement a copy assignment operator.
4. Implement a move constructor.
5. Implement a move assignment operator.
6. Implement a destructor.
7. Demonstrate the difference between copying and moving objects.
8. Display the source and destination object states after moving.
*/


/*
Problem 35: Move Semantics — Resource Ownership
File: 35_Move_Semantics_Buffer.cpp

Concepts: Copy Constructor, Copy Assignment Operator,
Move Constructor, Move Assignment Operator, std::move,
Resource Ownership, Rule of Five.
*/

#include <iostream>
#include <utility>

class Buffer {
private:
    int* data;
    int size;

public:
    // Parameterized constructor
    Buffer(int size) : size(size) {
        data = new int[size];

        for (int i = 0; i < size; i++) {
            data[i] = i + 10;
        }

        std::cout << "Parameterized Constructor Called" << std::endl;
    }

    // Copy constructor - Deep Copy
    Buffer(const Buffer& obj) : size(obj.size) {
        data = new int[size];

        for (int i = 0; i < size; i++) {
            data[i] = obj.data[i];
        }

        std::cout << "Copy Constructor Called" << std::endl;
    }

    // Copy assignment operator - Deep Copy
    Buffer& operator=(const Buffer& obj) {
        std::cout << "Copy Assignment Operator Called" << std::endl;

        if (this != &obj) {
            int* newData = new int[obj.size];

            for (int i = 0; i < obj.size; i++) {
                newData[i] = obj.data[i];
            }

            delete[] data;

            data = newData;
            size = obj.size;
        }

        return *this;
    }

    // Move constructor
    Buffer(Buffer&& obj) noexcept
        : data(obj.data), size(obj.size) {

        obj.data = nullptr;
        obj.size = 0;

        std::cout << "Move Constructor Called" << std::endl;
    }

    // Move assignment operator
    Buffer& operator=(Buffer&& obj) noexcept {
        std::cout << "Move Assignment Operator Called" << std::endl;

        if (this != &obj) {
            delete[] data;

            data = obj.data;
            size = obj.size;

            obj.data = nullptr;
            obj.size = 0;
        }

        return *this;
    }

    // Display buffer elements
    void display() const {
        if (data == nullptr) {
            std::cout << "Buffer is Empty" << std::endl;
            return;
        }

        for (int i = 0; i < size; i++) {
            std::cout << data[i] << " ";
        }

        std::cout << std::endl;
    }

    // Destructor
    ~Buffer() {
        delete[] data;
        std::cout << "Destructor Called" << std::endl;
    }
};

int main() {

    // Copy constructor demonstration
    Buffer buffer1(3);

    std::cout << "\n--- Copy Constructor ---" << std::endl;

    Buffer buffer2 = buffer1;

    std::cout << "Buffer 1: ";
    buffer1.display();

    std::cout << "Buffer 2: ";
    buffer2.display();

    // Move constructor demonstration
    std::cout << "\n--- Move Constructor ---" << std::endl;

    Buffer buffer3 = std::move(buffer1);

    std::cout << "Source Buffer 1: ";
    buffer1.display();

    std::cout << "Destination Buffer 3: ";
    buffer3.display();

    // Copy assignment demonstration
    Buffer buffer4(2);

    std::cout << "\n--- Copy Assignment Operator ---" << std::endl;

    buffer4 = buffer2;

    std::cout << "Buffer 4: ";
    buffer4.display();

    // Move assignment demonstration
    std::cout << "\n--- Move Assignment Operator ---" << std::endl;

    buffer4 = std::move(buffer3);

    std::cout << "Source Buffer 3: ";
    buffer3.display();

    std::cout << "Destination Buffer 4: ";
    buffer4.display();

    return 0;
}
/*
Parameterized Constructor Called

--- Copy Constructor ---
Copy Constructor Called
Buffer 1: 10 11 12
Buffer 2: 10 11 12

--- Move Constructor ---
Move Constructor Called
Source Buffer 1: Buffer is Empty
Destination Buffer 3: 10 11 12
Parameterized Constructor Called

--- Copy Assignment Operator ---
Copy Assignment Operator Called
Buffer 4: 10 11 12

--- Move Assignment Operator ---
Move Assignment Operator Called
Source Buffer 3: Buffer is Empty
Destination Buffer 4: 10 11 12

Destructor Called
Destructor Called
Destructor Called
Destructor Called




What is std::move()?
std::move() is available through:
#include <utility>

It does not itself move data or transfer ownership.
It converts an expression into an rvalue expression, allowing an appropriate move constructor 
or move assignment operator to be selected.

Example:
Buffer buffer2 = std::move(buffer1);

This selects:
Buffer(Buffer&& obj);

Provided that an appropriate move constructor is available.
*/