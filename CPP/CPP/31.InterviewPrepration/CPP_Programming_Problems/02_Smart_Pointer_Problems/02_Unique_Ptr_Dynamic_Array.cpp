/*
File: 02_Unique_Ptr_Dynamic_Array.cpp

Problem 2: Unique Pointer — Dynamic Array Management
Concepts: unique_ptr, Dynamic Arrays, unique_ptr<T[]>, Array Access, RAII.

Problem Statement
Create a class named ArrayManager that manages a dynamically allocated integer array using std::unique_ptr<int[]>.

Requirements:
1. Create private members: std::unique_ptr<int[]> data; and int size;.
2. Implement a constructor that dynamically allocates an integer array.
3. Initialize array elements using a loop.
4. Implement functions to insert and display array elements.
5. Demonstrate move construction and move assignment.
6. Demonstrate that copying the object is not allowed.
7. Explain how unique_ptr<int[]> automatically releases array memory.
*/


#include <iostream>
#include <memory>
#include <utility>

class ArrayManager {
  private:
    std::unique_ptr<int[]> data;
    int size;

  public:
    // Parameterized constructor
    ArrayManager(int size) : data(std::make_unique<int[]>(size)), size(size) {
        for (int i = 0; i < size; i++) {
            data[i] = i + 10;
        }

        std::cout << "ArrayManager Constructor Called" << std::endl;
    }

    // Insert array element
    void insert(int index, int value) {
        if (data && index >= 0 && index < size) {
            data[index] = value;
        }
    }

    // Display array elements
    void display() const {
        if (!data) {
            std::cout << "Array is Empty" << std::endl;
            return;
        }

        for (int i = 0; i < size; i++) {
            std::cout << data[i] << " ";
        }

        std::cout << std::endl;
    }
};

int main() {

    // 1. Normal construction
    ArrayManager array1(3);

    std::cout << "\nOriginal Array 1: ";
    array1.display();

    // 2. Move construction
    ArrayManager array2(std::move(array1));

    std::cout << "\n--- After Move Construction ---" << std::endl;

    std::cout << "Array 1: ";
    array1.display();

    std::cout << "Array 2: ";
    array2.display();

    // 3. Normal construction
    ArrayManager array3(2);

    array3.insert(0, 50);
    array3.insert(1, 60);

    std::cout << "\n--- Before Move Assignment ---" << std::endl;

    std::cout << "Array 2: ";
    array2.display();

    std::cout << "Array 3: ";
    array3.display();

    // 4. Move assignment
    array3 = std::move(array2);

    std::cout << "\n--- After Move Assignment ---" << std::endl;

    std::cout << "Array 2: ";
    array2.display();

    std::cout << "Array 3: ";
    array3.display();

    // 5. Copying is not allowed
    // ArrayManager array4 = array3;  // Compilation error
    // array1 = array3;               // Compilation error

    return 0;
}
/*
Output: 
ArrayManager Constructor Called

Original Array 1: 10 11 12

--- After Move Construction ---
Array 1: Array is Empty
Array 2: 10 11 12
ArrayManager Constructor Called

--- Before Move Assignment ---
Array 2: 10 11 12
Array 3: 50 60

--- After Move Assignment ---
Array 2: Array is Empty
Array 3: 10 11 12
*/