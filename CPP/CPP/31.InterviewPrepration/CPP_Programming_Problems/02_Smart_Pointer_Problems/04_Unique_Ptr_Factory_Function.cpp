/*
Problem 4: Unique Pointer — Factory Function
Concepts: unique_ptr, std::make_unique, Factory Function, Return by Value, Move Semantics.

File: 04_Unique_Ptr_Factory_Function.cpp

Problem Statement
Create a factory function that dynamically creates and returns different device objects 
using std::unique_ptr.

Requirements:
1. Create a base class named Device.
2. Create derived classes named Mobile and Laptop.
3. Implement a factory function that returns std::unique_ptr<Device>.
4. Create objects using std::make_unique.
5. Return the created object from the factory function.
6. Demonstrate runtime polymorphism using the returned pointer.
7. Explain why returning unique_ptr is safer than returning a raw pointer.
*/


/*
Problem 4: Unique Pointer — Factory Function
File: 04_Unique_Ptr_Factory_Function.cpp

Concepts: unique_ptr, make_unique, Factory Function,
Return by Value, Move Semantics, Runtime Polymorphism.
*/

#include <iostream>
#include <memory>
#include <string>

class Device {
  public:
    // Virtual function
    virtual void display() const = 0;

    // Virtual destructor
    virtual ~Device() {
        std::cout << "Device Destructor Called" << std::endl;
    }
};

class Mobile : public Device {
  private:
    std::string mobileName;

  public:
    // Parameterized constructor
    Mobile(std::string mobileName) : mobileName(mobileName) {
        std::cout << "Mobile Constructor Called" << std::endl;
    }

    // Override display function
    void display() const override {
        std::cout << "Device Type: Mobile" << std::endl;
        std::cout << "Mobile Name: " << mobileName << std::endl;
    }

    ~Mobile() override {
        std::cout << "Mobile Destructor Called" << std::endl;
    }
};

class Laptop : public Device {
  private:
    std::string laptopName;

  public:
    // Parameterized constructor
    Laptop(std::string laptopName) : laptopName(laptopName) {
        std::cout << "Laptop Constructor Called" << std::endl;
    }

    // Override display function
    void display() const override {
        std::cout << "Device Type: Laptop" << std::endl;
        std::cout << "Laptop Name: " << laptopName << std::endl;
    }

    ~Laptop() override {
        std::cout << "Laptop Destructor Called" << std::endl;
    }
};

// Factory function
std::unique_ptr<Device> createDevice(int choice) {
    if (choice == 1) {
        return std::make_unique<Mobile>("Samsung");
    }
    else if (choice == 2) {
        return std::make_unique<Laptop>("Dell");
    }

    return nullptr;
}

int main() {

    // Create Mobile using factory function
    std::cout << "--- Creating Mobile ---" << std::endl;

    std::unique_ptr<Device> device1 = createDevice(1);

    if (device1) {
        device1->display();
    }

    // Create Laptop using factory function
    std::cout << "\n--- Creating Laptop ---" << std::endl;

    std::unique_ptr<Device> device2 = createDevice(2);

    if (device2) {
        device2->display();
    }

    // Invalid device choice
    std::cout << "\n--- Invalid Device Choice ---" << std::endl;

    std::unique_ptr<Device> device3 = createDevice(3);

    if (!device3) {
        std::cout << "No Device Created" << std::endl;
    }

    return 0;
}
/*
--- Creating Mobile ---
Mobile Constructor Called
Device Type: Mobile
Mobile Name: Samsung

--- Creating Laptop ---
Laptop Constructor Called
Device Type: Laptop
Laptop Name: Dell

--- Invalid Device Choice ---
No Device Created
Laptop Destructor Called
Device Destructor Called
Mobile Destructor Called
Device Destructor Called

-----------------------------------------------------
What is a Factory Function?
A Factory Function is a function that creates objects and returns them to the caller.
Instead of creating objects directly in main(), we ask the factory function to create the 
required object.

For example:
std::unique_ptr<Device> device1 = createDevice(1);

Here, createDevice() decides which derived object should be created.
-----------------------------------------------------

Why does the factory function return std::unique_ptr<Device>?
std::unique_ptr<Device> createDevice(int choice)

The return type is a smart pointer to the base class.

This allows the function to return different derived objects:
return std::make_unique<Mobile>("Samsung");


Or:
return std::make_unique<Laptop>("Dell");

Both can be returned because unique_ptr<Mobile> and unique_ptr<Laptop> can be converted to 
unique_ptr<Device> through their converting move constructors.

-----------------------------------------------------
Why don't we explicitly use std::move() when returning?

Consider:
return std::make_unique<Mobile>("Samsung");

make_unique() returns a temporary unique_ptr<Mobile>.

The compiler automatically transfers ownership into the returned unique_ptr<Device>.

Therefore, writing std::move() is unnecessary here.
------------------------------------------------------
How does runtime polymorphism work?
std::unique_ptr<Device> device1 = createDevice(1);

device1->display();

Although device1 is a base-class smart pointer, it manages a Mobile object.
Because display() is virtual, the Mobile version is called.
Similarly, for Laptop, the Laptop version is called.

-------------------------------------------------------
Why is returning unique_ptr safer than returning a raw pointer?

Consider these two approaches.
Using a raw pointer:
Device* createDevice() {
    return new Mobile("Samsung");
}
The caller must manually release memory:
Device* device = createDevice();
device->display();
delete device;
If the caller forgets delete, memory can leak.



Using unique_ptr:
std::unique_ptr<Device> createDevice() {
    return std::make_unique<Mobile>("Samsung");
}

Usage:
std::unique_ptr<Device> device = createDevice();
device->display();
When device goes out of scope, the object is automatically destroyed.

--------------------------------------------
Q1. What is a Factory Function?
A function responsible for creating objects and returning them to the caller without 
exposing the object creation details.

Q2. Why does the factory function return a base-class unique pointer?
To return different derived-class objects through a common base-class interface while 
maintaining exclusive ownership.

Q3. Can unique_ptr<Mobile> be returned as unique_ptr<Device>?
Yes. The converting move constructor transfers ownership from the derived-class unique pointer 
to the base-class unique pointer.

Q4. Why is the base-class destructor virtual?
Because we are deleting derived-class objects through base-class pointers. 
A virtual destructor ensures the correct derived and base destructors execute.

Q5. Why is std::move() not required in the return statement?
Because the returned make_unique() result is a temporary object, which can be moved automatically.

Q6. What happens when the returned unique pointer goes out of scope?
It automatically destroys the managed object and releases its memory.

-------------------------------------------------------
Important:
A Factory Function hides object creation details and returns ownership through 
std::unique_ptr<Base>. 
This combines clean object creation, exclusive ownership, automatic memory management 
and runtime polymorphism.

*/