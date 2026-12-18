/*
Problem 36: Rule of Zero — Smart Pointer Resource Management
File: 36_Rule_of_Zero_Device.cpp

Problem 4: Smart Pointers and Rule of Zero - Device Class

Concepts: unique_ptr, Move Constructor, Move Assignment, Ownership Transfer, Rule of Zero.

Problem Statement
Create a class named `Device` that manages dynamically allocated memory using 
std::unique_ptr<int>.

Requirements
1. Create a private member: std::unique_ptr<int> data;
2. Implement a constructor to initialize the dynamically allocated integer.
3. Demonstrate move construction.
4. Demonstrate move assignment.
5. Try copying the object and understand why copying is not allowed.
6. Explain why this class follows the Rule of Zero.

Smart pointer and Rule of Zero
->Create a class called Device.

->It should contain:
std::unique_ptr<int> data;

->Requirements:
1. Implement a constructor.
2. Demonstrate move construction.
3. Demonstrate move assignment.
4. Observe why copying is not allowed.
5. Explain why this class follows Rule of Zero even though it has ownership of dynamically allocated memory.

*/
#include <iostream>      // For std::cout
#include <memory>        // For std::unique_ptr
#include <utility>       // For std::move
#include <type_traits>   // For std::is_move_constructible, std::is_move_assignable

class Device{
   private:
    std::unique_ptr<int> data;


   public:
    Device(int value) : data(std::make_unique<int>(value))
    {
        std::cout << "Device constructed with value: " << *data << '\n';
    }
    
    void display() const
    {
        if (data)
            std::cout << *data << '\n';
        else
            std::cout << "No data\n";
    }
};

int main()
{
    // Verify copy and move capabilities
    static_assert(!std::is_copy_constructible<Device>::value,"Device must not be copy constructible");

    static_assert(!std::is_copy_assignable<Device>::value,"Device must not be copy assignable");

    static_assert(std::is_move_constructible<Device>::value,"Device must be move constructible");

    static_assert(std::is_move_assignable<Device>::value,"Device must be move assignable");

    // 1. Normal construction
    Device d1(100);

    std::cout << "Original Device d1: ";
    d1.display();

    // 2. Move construction
    Device d2(std::move(d1));

    std::cout << "\nAfter Move Construction:\n";

    std::cout << "d1: ";
    d1.display();

    std::cout << "d2: ";
    d2.display();

    // 3. Normal construction
    Device d3(200);

    std::cout << "\nBefore Move Assignment:\n";

    std::cout << "d2: ";
    d2.display();

    std::cout << "d3: ";
    d3.display();

    // 4. Move assignment
    d3 = std::move(d2);

    std::cout << "\nAfter Move Assignment:\n";

    std::cout << "d2: ";
    d2.display();

    std::cout << "d3: ";
    d3.display();

    // 5. Copying is not allowed
    // Device d4 = d3;  // Compilation error
    // d1 = d3;         // Compilation error

    //5. Explain why this class follows the Rule of Zero even though it has ownership of dynamically allocated memory.
    // Ans: The Device class follows the Rule of Zero because it does not define 
    //any custom destructor, copy constructor, or copy assignment operator. The unique_ptr automatically manages the memory, ensuring proper
  return 0;
}
/*
Device constructed with value: 100
Original Device d1: 100

After Move Construction:
d1: No data
d2: 100
Device constructed with value: 200

Before Move Assignment:
d2: 100
d3: 200

After Move Assignment:
d2: No data
d3: 100


Interview Discussion
- Why can `unique_ptr` not be copied?
Ans: `std::unique_ptr` cannot be copied because it enforces unique ownership of the resource it manages. Copying a `unique_ptr` would violate this principle, as it would result in two pointers trying to manage the same resource, leading to potential double deletion and undefined behavior.

- What happens internally during `std::move()`?
Ans: Internally, `std::move()` performs a cast to an rvalue reference, which allows the move constructor or move assignment operator to be called. This transfers ownership of the resource from one object to another.

- What is the difference between move construction and move assignment?
Ans: Move construction occurs when an object of the same type is initialized with an rvalue of that type, while move assignment occurs when an existing object is assigned an rvalue of that type.

- Why does the compiler generate appropriate move operations here?
Ans: The compiler generates appropriate move operations for classes that have a user-defined destructor, copy constructor, or copy assignment operator. Since `Device` has a user-defined constructor and no explicit copy constructor or copy assignment operator, the compiler will generate default move operations.

- What is the Rule of Zero?
Ans: The Rule of Zero states that if a class has no user-defined destructor, copy constructor, or copy assignment operator, then it should not have any user-defined move constructor or move assignment operator either. This ensures that the class can be safely copied and moved without any risk of resource leaks or undefined behavior.

- Why don't we need to write a custom destructor?
Ans: We don't need to write a custom destructor because `std::unique_ptr` automatically manages the lifetime of the dynamically allocated integer. When the `Device` object is destroyed, its `data` member (a `std::unique_ptr<int>`) will automatically release the memory it manages.
*/