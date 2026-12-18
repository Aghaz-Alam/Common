/*
Problem 8: Weak Pointer — Observer Relationship
Concepts: weak_ptr, shared_ptr, lock(), expired(), Non-Owning References.

File: 08_Weak_Ptr_Observer_Relationship.cpp

Problem Statement
Create two classes named Device and DeviceMonitor to demonstrate non-owning observation using std::weak_ptr.

Requirements:
1. Create a Device class containing device details.
2. Create a DeviceMonitor class containing std::weak_ptr<Device>.
3. Create a Device object using std::make_shared.
4. Pass the shared pointer to DeviceMonitor.
5. Access the Device object using weak_ptr::lock().
6. Demonstrate how expired() identifies whether the Device object still exists.
7. Explain why weak_ptr does not increase the shared ownership count.
*/


#include <iostream>
#include <memory>
#include <string>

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

class DeviceMonitor {
private:
    std::weak_ptr<Device> device;

public:
    void setDevice(const std::shared_ptr<Device>& device) {
        this->device = device;
        std::cout << "Device Assigned to Monitor" << std::endl;
    }

    void displayDevice() const {
        if (device.expired()) {
            std::cout << "Device is No Longer Available"
                      << std::endl;
            return;
        }

        std::shared_ptr<Device> sharedDevice = device.lock();

        if (sharedDevice) {
            std::cout << "Device Details Through Monitor:"
                      << std::endl;
            sharedDevice->display();
        }
    }

    void checkDeviceStatus() const {
        if (device.expired()) {
            std::cout << "Device Status: Expired" << std::endl;
        } else {
            std::cout << "Device Status: Available" << std::endl;
        }
    }
};

int main() {

    DeviceMonitor monitor;

    // Create a Device using shared_ptr
    std::shared_ptr<Device> device =
        std::make_shared<Device>(101, "Laptop");

    std::cout << "\n--- Initial Ownership ---" << std::endl;
    std::cout << "Reference Count: "
              << device.use_count() << std::endl;

    // Pass shared_ptr to DeviceMonitor
    monitor.setDevice(device);

    std::cout << "\n--- After Assigning Device to Monitor ---"
              << std::endl;
    std::cout << "Reference Count: "
              << device.use_count() << std::endl;

    // Check whether Device exists
    monitor.checkDeviceStatus();

    // Access Device through weak_ptr::lock()
    std::cout << "\n--- Accessing Device Through Monitor ---"
              << std::endl;
    monitor.displayDevice();

    std::cout << "\nReference Count After lock(): "
              << device.use_count() << std::endl;

    // Release the shared ownership
    device.reset();

    std::cout << "\n--- After Resetting Original Shared Pointer ---"
              << std::endl;

    // Check whether Device still exists
    monitor.checkDeviceStatus();

    // Attempt to access Device through monitor
    monitor.displayDevice();

    return 0;
}
/*
Output:
Device Constructor Called

--- Initial Ownership ---
Reference Count: 1
Device Assigned to Monitor

--- After Assigning Device to Monitor ---
Reference Count: 1
Device Status: Available

--- Accessing Device Through Monitor ---
Device Details Through Monitor:
Device ID: 101
Device Name: Laptop

Reference Count After lock(): 1

Device Destructor Called

--- After Resetting Original Shared Pointer ---
Device Status: Expired
Device is No Longer Available


--------------------------------------------
A. What is std::weak_ptr?
std::weak_ptr is a smart pointer that observes an object managed by shared_ptr without 
taking ownership of that object.

In simple words:
- shared_ptr owns the object.
- weak_ptr only observes the object.
- weak_ptr does not keep the object alive.
- When the last shared_ptr releases ownership, the object is destroyed.

Declaration:
std::weak_ptr<Device> device;
This declares a weak pointer that can observe a Device object managed by shared_ptr.

----------------------------------------------------
B. How do we assign a shared_ptr to a weak_ptr?
In our program:
void setDevice(const std::shared_ptr<Device>& device) {
    this->device = device;
}

And in main():
monitor.setDevice(device);

Here:
1. The shared pointer is passed to setDevice().
2. The monitor's weak pointer observes the same Device object.
3. No new ownership is created.
4. The shared ownership count remains 1.
Important: The parameter is a reference to shared_ptr, so passing it does not create an 
additional shared owner either.
----------------------------------------------
C. What is lock()?
lock() attempts to obtain a shared_ptr from a weak_ptr.
Syntax:
std::shared_ptr<Device> sharedDevice = device.lock();

There are two possible situations:

Situation 1: Device is still alive
- lock() returns a valid shared_ptr.
- Temporary shared ownership is obtained.
- The reference count increases while that returned shared pointer exists.

Situation 2: Device has already been destroyed
- lock() returns an empty shared_ptr.
- No ownership is obtained.
- We must not access the destroyed object.
For this reason, always check the returned pointer before accessing the object:
std::shared_ptr<Device> sharedDevice = device.lock();

if (sharedDevice) {
    sharedDevice->display();
}

------------------------------------
D. What is expired()?
expired() checks whether the object observed by a weak_ptr has already been destroyed.
Syntax:
device.expired();

It returns:
- false — the observed object is still alive.
- true — the observed object has expired.

Example:
if (device.expired()) {
    std::cout << "Device is No Longer Available";
} else {
    std::cout << "Device is Available";
}

Important: expired() is useful for checking status, but another owner could release the 
object immediately afterward. Use lock() when you need to safely obtain access to the object.

---------------------------------------------------
Q1. What is weak_ptr in C++?
weak_ptr is a smart pointer that observes an object managed by shared_ptr without 
sharing ownership.

Q2. Does weak_ptr increase the reference count?
No. It does not increase the shared ownership count.

Q3. Why can't we directly access an object using weak_ptr?
Because the object might already have been destroyed. 
We must first call lock() to obtain a valid shared_ptr.

Q4. What does lock() return?
It returns a shared_ptr if the observed object still exists; otherwise, 
it returns an empty shared_ptr.

Q5. What is the purpose of expired()?
It checks whether the observed object has already been destroyed.

Q6. Does weak_ptr keep an object alive?
No. Only shared owners keep the object alive.

Q7. Where do we use weak_ptr?
Common use cases include:
- Observer relationships.
- Parent-child relationships where the child should not own the parent.
- Breaking circular references between shared_ptr objects.
- Caches that should not keep objects alive unnecessarily.

Q8. What happens if all shared pointers are destroyed but a weak pointer still exists?
The managed object is destroyed. 
The weak pointer becomes expired, although its control-block information can remain until 
weak references are also released.
*/

