/*
Problem 12: Custom Deleter — Device Resource
Concepts: unique_ptr, Lambda Deleter, Custom Resource Cleanup, RAII.

File: 12_Custom_Deleter_Device_Resource.cpp

Problem Statement
Create a class named Device that manages a simulated hardware resource using std::unique_ptr with a lambda-based custom deleter.

Requirements:
1. Create a Device class containing device details.
2. Dynamically allocate a Device object.
3. Implement a lambda expression as a custom deleter.
4. Display device details using the smart pointer.
5. Demonstrate automatic resource cleanup when the pointer goes out of scope.
6. Transfer ownership of the Device object using std::move.
7. Explain how lambda expressions can be used as custom deleters.
*/


#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Device {
private:
    int deviceId;
    std::string deviceName;

public:
    Device(int id, std::string name)
        : deviceId(id), deviceName(name) {
        std::cout << "Device Constructor Called" << std::endl;
    }

    void display() const {
        std::cout << "Device ID: " << deviceId << std::endl;
        std::cout << "Device Name: " << deviceName << std::endl;
    }

    ~Device() {
        std::cout << "Device Destructor Called" << std::endl;
    }
};

int main() {

    // Lambda expression as a custom deleter
    auto deviceDeleter = [](Device* device) {
        if (device != nullptr) {
            std::cout << "Custom Deleter Called" << std::endl;
            std::cout << "Releasing Device Resource..." << std::endl;

            delete device;

            std::cout << "Device Resource Released" << std::endl;
        }
    };

    // Dynamically allocate Device and manage it with unique_ptr
    std::unique_ptr<Device, decltype(deviceDeleter)> device1(
        new Device(101, "Infotainment System"),
        deviceDeleter
    );

    std::cout << "\n--- Original Device ---" << std::endl;
    device1->display();

    // Transfer ownership to device2
    std::unique_ptr<Device, decltype(deviceDeleter)> device2(
        std::move(device1)
    );

    std::cout << "\n--- After Ownership Transfer ---" << std::endl;

    if (!device1) {
        std::cout << "device1 is Empty" << std::endl;
    }

    if (device2) {
        std::cout << "device2 Owns the Device" << std::endl;
        device2->display();
    }

    std::cout << "\n--- Leaving Main Scope ---" << std::endl;

    // device2 automatically invokes the custom deleter
    // when it goes out of scope.

    return 0;
}
/*
Device Constructor Called

--- Original Device ---
Device ID: 101
Device Name: Infotainment System

--- After Ownership Transfer ---
device1 is Empty
device2 Owns the Device
Device ID: 101
Device Name: Infotainment System

--- Leaving Main Scope ---
Custom Deleter Called
Releasing Device Resource...
Device Destructor Called
Device Resource Released


-----------------------------------------------------

A. What is a custom deleter?
A custom deleter tells a smart pointer how to release its managed resource.

Normally:
std::unique_ptr<Device> device(
    new Device(101, "Infotainment System")
);


When the pointer goes out of scope, unique_ptr automatically uses delete to destroy the object.

But sometimes we need additional cleanup operations before or after destroying an object.

For example:
- Release a hardware resource.
- Close a file.
- Release an operating-system handle.
- Perform custom cleanup before deleting an object.
We can provide our own deleter for these operations.

---------------------------------------------------------------

B. How does a lambda work as a custom deleter?
In our program:
auto deviceDeleter = [](Device* device) {
    if (device != nullptr) {
        std::cout << "Custom Deleter Called" << std::endl;

        delete device;
    }
};


Let's understand it:
Part	Meaning
auto	Compiler deduces the lambda's type
[]	Lambda capture list
(Device* device)	Parameter accepting the raw Device pointer
{ }	Cleanup operations
delete device	Destroys the Device object and releases its dynamically allocated memory

The lambda is executed automatically when the owning unique_ptr is destroyed.

------------------------------------------------------

C. Why do we use decltype(deviceDeleter)?
Look at the declaration:
std::unique_ptr<Device, decltype(deviceDeleter)> device1(
    new Device(101, "Infotainment System"),
    deviceDeleter
);


The general syntax is:
std::unique_ptr<DataType, DeleterType> pointer(
    resource,
    deleter
);


In our example:
- Device is the managed object type.
- decltype(deviceDeleter) obtains the lambda's compiler-generated type.
- new Device(...) dynamically creates the object.
- deviceDeleter tells unique_ptr how to destroy it.
Why not simply write std::unique_ptr<Device>?

Because that declaration uses the default deleter. Here, we want unique_ptr to use our lambda instead.

-------------------------------------------------------

D. How does std::move() transfer ownership?
Consider:
std::unique_ptr<Device, decltype(deviceDeleter)> device2(
    std::move(device1)
);


Before moving:
- device1 owns the Device object.
- device2 does not exist yet.
After moving:
- device2 owns the Device object.
- device1 becomes empty.
- The Device object is not copied or recreated.
- The custom deleter is transferred along with the ownership.

Before ownership transfer:
                            device1
                             Owner
                           Device 101
                                |
                         std::move(device1)

After ownership transfer
            device1               device2
              Empty                Owner
                                 Device 101

-------------------------------------------

E. How does automatic cleanup happen?
At the end of main():
return 0;

device2 goes out of scope.

Its destructor automatically invokes the custom deleter:
deviceDeleter(device);


The custom deleter executes:
delete device;

This calls the Device destructor and releases the dynamically allocated memory.
We do not need to manually delete the Device object.

--------------------------------------------------

Q1. What is a custom deleter?
A custom deleter is a user-defined cleanup operation that tells a smart pointer 
how to release its managed resource.

Q2. Can we use a lambda expression as a custom deleter?
Yes. A lambda can define the cleanup logic and be passed to unique_ptr.

Q3. Why do we use decltype() with a lambda deleter?
Because every lambda has a unique compiler-generated type. 
decltype() obtains that type so it can be specified as the second template argument of unique_ptr.

Q4. What happens when a unique pointer with a custom deleter goes out of scope?
Its destructor automatically invokes the custom deleter.

Q5. Does std::move() call the custom deleter?
No. It transfers ownership. 
The deleter is invoked when the final owning unique_ptr is destroyed or reset.

Q6. What happens to the custom deleter during ownership transfer?
The destination unique_ptr receives the deleter along with the managed resource. 
In this example, the lambda is stateless, so it is straightforwardly movable.

Q7. Can we use a function instead of a lambda as a custom deleter?
Yes. A function or function object can also be used as a custom deleter.

Q8. What is the relationship between custom deleters and RAII?
RAII connects resource cleanup to object lifetime. 
A custom deleter lets a smart pointer perform the correct cleanup automatically 
when its lifetime ends.

8. Important Concepts to Remember
- unique_ptr provides exclusive ownership.
- A lambda can define custom cleanup logic.
- decltype() obtains the lambda's type.
- std::move() transfers ownership.
- The custom deleter executes automatically when the owning pointer releases the resource.
- The Device destructor is called by delete device inside the custom deleter.

Important: A lambda-based custom deleter allows unique_ptr to perform user-defined 
cleanup automatically. 
This combines exclusive ownership, RAII, and custom resource management in one design.
*/