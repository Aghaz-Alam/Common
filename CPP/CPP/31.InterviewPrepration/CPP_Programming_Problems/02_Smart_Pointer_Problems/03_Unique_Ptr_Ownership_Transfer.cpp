/*
Problem 3: Unique Pointer — Ownership Transfer Between Classes
Concepts: unique_ptr, Move Semantics, Ownership Transfer, std::move.
File: 03_Unique_Ptr_Ownership_Transfer.cpp
Problem Statement

Create two classes named Device and DeviceManager to demonstrate ownership transfer using std::unique_ptr.

Requirements:
1. Create a Device class containing device details.
2. Create a DeviceManager class containing std::unique_ptr<Device>.
3. Implement a function to accept ownership of a Device object.
4. Transfer ownership from main() to DeviceManager using std::move.
5. Demonstrate that the original pointer becomes empty after ownership transfer.
6. Display device details through the manager.
7. Explain why two unique_ptr objects cannot own the same object.
*/


/*
Problem 3: Unique Pointer — Ownership Transfer Between Classes
File: 03_Unique_Ptr_Ownership_Transfer.cpp

Concepts: unique_ptr, Move Semantics, Ownership Transfer,
std::move, RAII.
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
    // Parameterized constructor
    Device(int deviceId, std::string deviceName) : deviceId(deviceId), deviceName(deviceName) {

        std::cout << "Device Constructor Called" << std::endl;
    }

    // Display device details
    void display() const {
        std::cout << "Device ID: " << deviceId << std::endl;
        std::cout << "Device Name: " << deviceName << std::endl;
    }

    // Destructor
    ~Device() {
        std::cout << "Device Destructor Called" << std::endl;
    }
};

class DeviceManager {
  private:
    std::unique_ptr<Device> device;

  public:
    // Accept ownership of Device
    void addDevice(std::unique_ptr<Device> device) {
        this->device = std::move(device);

        std::cout << "Device Ownership Transferred to Manager" << std::endl;
    }

    // Display device details
    void displayDevice() const {
        if (device) {
            device->display();
        }
        else {
            std::cout << "No Device Available" << std::endl;
        }
    }
};

int main() {

    // 1. Create Device using unique_ptr
    std::unique_ptr<Device> device = std::make_unique<Device>(101, "Laptop");

    std::cout << "\n--- Before Ownership Transfer ---" << std::endl;

    std::cout << "Original Pointer: ";
    if (device) {
        device->display();
    }

    // 2. Create DeviceManager
    DeviceManager manager;

    // 3. Transfer ownership to DeviceManager
    manager.addDevice(std::move(device));

    // 4. Check original pointer
    std::cout << "\n--- After Ownership Transfer ---" << std::endl;

    if (!device) {
        std::cout << "Original Device Pointer is Empty" << std::endl;
    }

    // 5. Display device through DeviceManager
    std::cout << "\n--- Device Details Through Manager ---" << std::endl;

    manager.displayDevice();

    return 0;
}
/*
Output:
Device Constructor Called

--- Before Ownership Transfer ---
Original Pointer: Device ID: 101
Device Name: Laptop
Device Ownership Transferred to Manager

--- After Ownership Transfer ---
Original Device Pointer is Empty

--- Device Details Through Manager ---
Device ID: 101
Device Name: Laptop
Device Destructor Called
*/