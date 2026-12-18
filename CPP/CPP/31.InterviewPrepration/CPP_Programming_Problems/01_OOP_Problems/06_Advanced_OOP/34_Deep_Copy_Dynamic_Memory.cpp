/* Problem 34: Deep Copy — Dynamic Memory Management
   File: 34_Deep_Copy_Dynamic_Memory.cpp

   Concepts: Deep Copy, Dynamic Memory, Constructor, Destructor.

   Problem Statement
   Create a class that manages dynamic memory and demonstrates the need for deep copying.

   Requirements
   1. Create a class String with a dynamically allocated character array.
   2. Implement a constructor that initializes the array.
   3. Implement a copy constructor that performs a deep copy.
   4. Implement an assignment operator that performs a deep copy.
   5. Demonstrate the behavior of shallow vs. deep copying.
   6. Ensure proper memory management to avoid leaks and undefined behavior.
*/



#include <iostream>
#include <cstring>

class String {
private:
    char* data;

public:
    // Parameterized constructor
    String(const char* text) {
        data = new char[strlen(text) + 1];
        strcpy(data, text);

        std::cout << "Parameterized Constructor Called" << std::endl;
    }

    // Copy constructor - Deep Copy
    String(const String& obj) {
        data = new char[strlen(obj.data) + 1];
        strcpy(data, obj.data);

        std::cout << "Copy Constructor Called" << std::endl;
    }

    // Copy assignment operator - Deep Copy
    String& operator=(const String& obj) {
        std::cout << "Copy Assignment Operator Called" << std::endl;

        if (this != &obj) {
            delete[] data;

            data = new char[strlen(obj.data) + 1];
            strcpy(data, obj.data);
        }

        return *this;
    }

    // Modify string
    void modify(const char* text) {
        delete[] data;

        data = new char[strlen(text) + 1];
        strcpy(data, text);
    }

    // Display string
    void display() const {
        std::cout << data << std::endl;
    }

    // Destructor
    ~String() {
        delete[] data;
        std::cout << "Destructor Called" << std::endl;
    }
};

int main() {
    // Create original object
    String string1("Hello");

    // Deep copy using copy constructor
    String string2 = string1;

    std::cout << "\n--- Before Modification ---" << std::endl;
    std::cout << "String 1: ";
    string1.display();

    std::cout << "String 2: ";
    string2.display();

    // Modify copied object
    string2.modify("World");

    std::cout << "\n--- After Modification ---" << std::endl;
    std::cout << "String 1: ";
    string1.display();

    std::cout << "String 2: ";
    string2.display();

    // Deep copy using assignment operator
    String string3("Welcome");
    string3 = string1;

    std::cout << "\n--- After Copy Assignment ---" << std::endl;
    std::cout << "String 1: ";
    string1.display();

    std::cout << "String 3: ";
    string3.display();

    return 0;
}
/*
Output:
Parameterized Constructor Called
Copy Constructor Called

--- Before Modification ---
String 1: Hello
String 2: Hello

--- After Modification ---
String 1: Hello
String 2: World
Parameterized Constructor Called
Copy Assignment Operator Called

--- After Copy Assignment ---
String 1: Hello
String 3: Hello
Destructor Called
Destructor Called
Destructor Called
*/

/*
Problem 34: Deep Copy — Dynamic Resource Management
File: 34_Deep_Copy_Dynamic_Memory.cpp

Concepts: Copy Constructor, Copy Assignment Operator, Deep Copy, Dynamic Memory, Rule of Three.

Problem Statement
Create a Buffer class that manages dynamically allocated memory and supports deep copying.

Requirements
1. Declare a pointer and size as private members.
2. Allocate memory dynamically using a constructor.
3. Implement a copy constructor that performs deep copying.
4. Implement a copy assignment operator that handles self-assignment.
5. Implement a destructor to release allocated memory.
6. Demonstrate that modifying one copied object does not affect another object.
*/


#include <iostream>

class Buffer {
private:
    int* data;
    int size;

public:
    // Parameterized constructor
    Buffer(int size) : size(size) {
        data = new int[size];

        for (int i = 0; i < size; i++) {
            data[i] = 0;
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

    // Modify buffer element
    void modify(int index, int value) {
        if (index >= 0 && index < size) {
            data[index] = value;
        }
    }

    // Display buffer elements
    void display() const {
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
    // Create original buffer
    Buffer buffer1(3);

    buffer1.modify(0, 10);
    buffer1.modify(1, 20);
    buffer1.modify(2, 30);

    // Deep copy using copy constructor
    Buffer buffer2 = buffer1;

    std::cout << "\n--- Before Modification ---" << std::endl;

    std::cout << "Buffer 1: ";
    buffer1.display();

    std::cout << "Buffer 2: ";
    buffer2.display();

    // Modify copied buffer
    buffer2.modify(0, 100);

    std::cout << "\n--- After Modification ---" << std::endl;

    std::cout << "Buffer 1: ";
    buffer1.display();

    std::cout << "Buffer 2: ";
    buffer2.display();

    // Deep copy using assignment operator
    Buffer buffer3(2);
    buffer3 = buffer1;

    std::cout << "\n--- After Copy Assignment ---" << std::endl;

    std::cout << "Buffer 1: ";
    buffer1.display();

    std::cout << "Buffer 3: ";
    buffer3.display();

    return 0;
}
/*
Output:
Parameterized Constructor Called
Copy Constructor Called

--- Before Modification ---
Buffer 1: 10 20 30
Buffer 2: 10 20 30

--- After Modification ---
Buffer 1: 10 20 30
Buffer 2: 100 20 30
Parameterized Constructor Called
Copy Assignment Operator Called

--- After Copy Assignment ---
Buffer 1: 10 20 30
Buffer 3: 10 20 30
Destructor Called
Destructor Called
Destructor Called



Question: Why do we need a copy constructor and copy assignment operator when a class contains 
a raw pointer?

Answer: Because the compiler-generated versions perform member-wise copying, which copies the 
pointer address rather than the dynamically allocated data. 

This can cause shared ownership problems, dangling pointers and double deletion. 
Implementing deep copying gives each object its own independent memory.
*/