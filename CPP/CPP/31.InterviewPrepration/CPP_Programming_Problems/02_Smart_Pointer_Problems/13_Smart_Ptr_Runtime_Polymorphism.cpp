/*
Problem 13: Smart Pointers with Runtime Polymorphism
Concepts: unique_ptr, Inheritance, Virtual Functions, Virtual Destructor, Runtime Polymorphism.

File: 13_Smart_Ptr_Runtime_Polymorphism.cpp

Problem Statement
Create a class hierarchy that demonstrates runtime polymorphism using std::unique_ptr and a base-class pointer.

Requirements:
1. Create an abstract base class named Device.
2. Declare virtual functions such as start() and stop().
3. Create derived classes named Mobile, Laptop, and Tablet.
4. Store derived objects in std::vector<std::unique_ptr<Device>>.
5. Create objects using std::make_unique.
6. Call overridden functions using a common base-class interface.
7. Implement a virtual destructor in the base class.
8. Explain how unique_ptr manages derived objects through base-class pointers.
*/


#include <iostream>
#include <memory>
#include <vector>
#include <string>

class Device {
  public:
    // Pure virtual functions
    virtual void start() = 0;
    virtual void stop() = 0;

    // Virtual destructor
    virtual ~Device() {
        std::cout << "Device Destructor Called" << std::endl;
    }
};

class Mobile : public Device {
  private:
    std::string brand;

  public:
    Mobile(std::string brand) : brand(brand) {
        std::cout << "Mobile Constructor Called" << std::endl;
    }

    void start() override {
        std::cout << brand << " Mobile Started" << std::endl;
    }

    void stop() override {
        std::cout << brand << " Mobile Stopped" << std::endl;
    }

    ~Mobile() override {
        std::cout << "Mobile Destructor Called" << std::endl;
    }
};

class Laptop : public Device {
  private:
    std::string brand;

  public:
    Laptop(std::string brand) : brand(brand) {
        std::cout << "Laptop Constructor Called" << std::endl;
    }

    void start() override {
        std::cout << brand << " Laptop Started" << std::endl;
    }

    void stop() override {
        std::cout << brand << " Laptop Stopped" << std::endl;
    }

    ~Laptop() override {
        std::cout << "Laptop Destructor Called" << std::endl;
    }
};

class Tablet : public Device {
  private:
    std::string brand;

  public:
    Tablet(std::string brand) : brand(brand) {
        std::cout << "Tablet Constructor Called" << std::endl;
    }

    void start() override {
        std::cout << brand << " Tablet Started" << std::endl;
    }

    void stop() override {
        std::cout << brand << " Tablet Stopped" << std::endl;
    }

    ~Tablet() override {
        std::cout << "Tablet Destructor Called" << std::endl;
    }
};

int main() {

    // Store different derived objects using base-class unique_ptr
    std::vector<std::unique_ptr<Device>> devices;

    devices.push_back(std::make_unique<Mobile>("Samsung"));
    devices.push_back(std::make_unique<Laptop>("Dell"));
    devices.push_back(std::make_unique<Tablet>("Apple"));

    std::cout << "\n--- Starting All Devices ---" << std::endl;

    for (const auto& device : devices) {
        device->start();
    }

    std::cout << "\n--- Stopping All Devices ---" << std::endl;

    for (const auto& device : devices) {
        device->stop();
    }

    std::cout << "\n--- Leaving Main Scope ---" << std::endl;

    return 0;
}
/*
Mobile Constructor Called
Laptop Constructor Called
Tablet Constructor Called

--- Starting All Devices ---
Samsung Mobile Started
Dell Laptop Started
Apple Tablet Started

--- Stopping All Devices ---
Samsung Mobile Stopped
Dell Laptop Stopped
Apple Tablet Stopped

--- Leaving Main Scope ---
Mobile Destructor Called
Device Destructor Called
Laptop Destructor Called
Device Destructor Called
Tablet Destructor Called
Device Destructor Called



-------------------------------------------

A. What is an abstract base class?
An abstract class is a class that cannot be instantiated directly.

In our program:
class Device {
  public:
    virtual void start() = 0;
    virtual void stop() = 0;
};

The functions start() and stop() are pure virtual functions.

The = 0 indicates that the derived classes must provide their implementations to become 
concrete classes.

We cannot create an object like this:
// Device device; // Compilation error

But we can use a base-class pointer to refer to derived objects.

--------------------------------------------------------


B. What is runtime polymorphism?
Runtime polymorphism means that the function implementation is selected at runtime 
based on the actual object type.

For example:
Device* device = new Mobile("Samsung");

device->start();

Although device is a base-class pointer, it calls Mobile::start() because the actual object 
is Mobile.

In our program, the same concept works through unique_ptr.
for (const auto& device : devices) {
    device->start();
}

The loop uses one common interface, but each object executes its own overridden function.
Actual object	Function executed
Mobile	        Mobile::start()
Laptop	        Laptop::start()
Tablet	        Tablet::start()

-----------------------------------------------------

C. Why do we use std::vector<std::unique_ptr<Device>>?
std::vector<std::unique_ptr<Device>> devices;

Let's break this declaration down:
- vector stores a collection of elements.
- unique_ptr<Device> means each element exclusively owns a Device object.
- Device is the base class.
- Different derived objects can be stored through the base-class pointer.

For example:
devices.push_back(std::make_unique<Mobile>("Samsung"));
devices.push_back(std::make_unique<Laptop>("Dell"));
devices.push_back(std::make_unique<Tablet>("Apple"));

Although the vector stores unique_ptr<Device>, it can manage Mobile, Laptop, and Tablet objects.
This works because unique_ptr<Derived> can be moved into a compatible unique_ptr<Base>.

-------------------------------------------------------

D. Why do we need a virtual destructor?
Consider:
virtual ~Device() {
    std::cout << "Device Destructor Called" << std::endl;
}

Our derived objects are managed through unique_ptr<Device>.
When the vector is destroyed, each unique_ptr<Device> deletes its managed object 
through the base-class pointer.

The virtual destructor ensures that the derived destructor is called first, 
followed by the base destructor.

For example, destroying a Mobile object produces:
Mobile Destructor Called
Device Destructor Called


Without a virtual base destructor, deleting a derived object through a base pointer results 
in undefined behavior.

Remember: If a class is intended to be used polymorphically and objects may be deleted 
through base-class pointers, give it a virtual destructor.


---------------------------------------------------

Q1. Can we store derived objects inside vector<unique_ptr<Base>>?
Yes. A unique_ptr<Derived> can be moved into a compatible unique_ptr<Base>, 
allowing polymorphic storage.

Q2. Why do we use a virtual destructor in the base class?
To ensure the derived destructor executes correctly when an object is destroyed through 
a base-class pointer.

Q3. Why can't we copy a unique_ptr?
Because unique_ptr provides exclusive ownership. 
Copying would create multiple owners, violating its ownership rule.

Q4. How does make_unique<Mobile>() become a unique_ptr<Device>?
C++ provides a converting move constructor for compatible unique_ptr types. 
It transfers ownership from unique_ptr<Mobile> to unique_ptr<Device>.

Q5. What is runtime polymorphism in this program?
The same base-class interface calls different derived-class implementations at runtime.

Q6. Why use const auto& in the range-based loop?
It allows us to access each vector element without copying the unique_ptr. 
The const prevents modifying or moving ownership from the vector element inside that loop.

Q7. What happens when the vector is destroyed?
Its unique_ptr elements are destroyed, and each managed derived object is automatically deleted.

Q8. Can we use shared_ptr instead of unique_ptr here?
Yes, but only if shared ownership is genuinely required. 
If the vector should be the sole owner of each Device, unique_ptr is the more appropriate choice.

8. Important Concepts to Remember
- unique_ptr<Base> can own derived objects.
- make_unique<Derived>() creates derived objects safely.
- Converting move transfers ownership from derived to base smart pointer.
- Virtual functions enable runtime polymorphism.
- Virtual destructors ensure correct destruction through base pointers.
- vector<unique_ptr<Base>> manages different derived objects through one common interface.
- RAII automatically releases resources when the vector is destroyed.

Important: std::vector<std::unique_ptr<Device>> allows us to store and manage different 
derived objects using one common base-class interface, 
while preserving runtime polymorphism and automatic memory cleanup.
*/