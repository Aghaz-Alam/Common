/*
Problem 33: Virtual Destructor — Base-Class Pointer
File: 33_Virtual_Destructor.cpp

Concepts: Virtual Destructor, Inheritance, Dynamic Memory, Object Destruction.

Problem Statement
Create a class hierarchy that demonstrates the importance of virtual destructors.

Requirements
1. Create a base class Device with a destructor.
2. Create a derived class Sensor with its own destructor.
3. Allocate a derived-class object dynamically.
4. Delete the object using a base-class pointer.
5. Demonstrate the behavior with and without a virtual destructor.
6. Ensure proper destruction of derived and base-class resources.
*/


/*
Problem 33: Virtual Destructor — Base-Class Pointer
File: 33_Virtual_Destructor.cpp

Concepts: Virtual Destructor, Inheritance, Dynamic Memory.
*/

#include <iostream>
class Device {
  public:
    Device() {
        std::cout << "Device Constructor Called" << std::endl;
    }

    // Virtual destructor
    virtual ~Device() {
        std::cout << "Device Destructor Called" << std::endl;
    }
};

class Sensor : public Device {
  public:
    Sensor() {
        std::cout << "Sensor Constructor Called" << std::endl;
    }

    ~Sensor() override {
        std::cout << "Sensor Destructor Called" << std::endl;
    }
};

int main() {
    // Dynamically allocate a Sensor object
    Device* device = new Sensor();

    std::cout << "\n--- Deleting Through Base-Class Pointer ---" << std::endl;

    delete device;

    return 0;
}
/*
Expected Output:
Device Constructor Called
Sensor Constructor Called

--- Deleting Through Base-Class Pointer ---
Sensor Destructor Called
Device Destructor Called
*/