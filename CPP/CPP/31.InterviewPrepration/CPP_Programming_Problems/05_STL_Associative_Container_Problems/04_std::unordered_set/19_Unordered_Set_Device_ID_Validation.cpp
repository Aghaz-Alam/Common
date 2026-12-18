/*
Problem 19: Unique Device ID Validation
File: 19_Unordered_Set_Device_ID_Validation.cpp

Concepts: std::unordered_set, Unique Key Validation, Hashing, Insertion Result.

Problem Statement
Create a device registration system that ensures every device has a unique ID.

Requirements
1. Create an unordered_set to store device IDs.
2. Register new device IDs.
3. Reject duplicate IDs.
4. Display a message indicating whether registration succeeded.
5. Remove a device ID when a device is decommissioned.
6. Search for a registered device.
7. Display all registered device IDs.
*/

#include <iostream>
#include <unordered_set>

int main()
{
    // Step 1: Create an unordered_set to store device IDs
    std::unordered_set<int> deviceIDs;

    // Step 2: Register device IDs
    std::cout << "Device Registration:\n";

    std::pair<std::unordered_set<int>::iterator, bool> result1 = deviceIDs.insert(1001);

    if (result1.second)
    {
        std::cout << "Device 1001 registered successfully.\n";
    }
    else
    {
        std::cout << "Device 1001 already exists. Registration rejected.\n";
    }

    std::pair<std::unordered_set<int>::iterator, bool> result2 = deviceIDs.insert(1002);

    if (result2.second)
    {
        std::cout << "Device 1002 registered successfully.\n";
    }
    else
    {
        std::cout << "Device 1002 already exists. Registration rejected.\n";
    }

    std::pair<std::unordered_set<int>::iterator, bool> result3 =
        deviceIDs.insert(1003);

    if (result3.second)
    {
        std::cout << "Device 1003 registered successfully.\n";
    }
    else
    {
        std::cout << "Device 1003 already exists. Registration rejected.\n";
    }

    // Step 3: Attempt to register a duplicate ID
    std::cout << "\nDuplicate Registration:\n";

    auto duplicateResult = deviceIDs.insert(1002);

    if (duplicateResult.second)
    {
        std::cout << "Device 1002 registered successfully.\n";
    }
    else
    {
        std::cout << "Device 1002 already exists. Registration rejected.\n";
    }

    // Step 4: Search for a registered device
    int searchID = 1003;

    std::cout << "\nDevice Search:\n";

    auto searchResult = deviceIDs.find(searchID);

    if (searchResult != deviceIDs.end())
    {
        std::cout << "Device " << searchID << " is registered.\n";
    }
    else
    {
        std::cout << "Device " << searchID << " is not registered.\n";
    }

    // Step 5: Remove a device when decommissioned
    int removeID = 1001;

    std::cout << "\nDevice Decommission:\n";

    if (deviceIDs.erase(removeID) > 0)
    {
        std::cout << "Device " << removeID << " decommissioned successfully.\n";
    }
    else
    {
        std::cout << "Device " << removeID << " not found.\n";
    }

    // Step 6: Display all registered device IDs
    std::cout << "\nRegistered Device IDs:\n";

    if (deviceIDs.empty())
    {
        std::cout << "No devices are currently registered.\n";
    }
    else
    {
        for (const auto& id : deviceIDs)
        {
            std::cout << id << "\n";
        }
    }

    // Step 7: Display total registered devices
    std::cout << "\nTotal Registered Devices: " << deviceIDs.size() << "\n";

    return 0;
}
/*
Expected Output
Device Registration:
Device 1001 registered successfully.
Device 1002 registered successfully.
Device 1003 registered successfully.

Duplicate Registration:
Device 1002 already exists. Registration rejected.

Device Search:
Device 1003 is registered.

Device Decommission:
Device 1001 decommissioned successfully.

Registered Device IDs:
1003
1002

Total Registered Devices: 2

The order of registered IDs may vary because unordered_set does not guarantee iteration order.


--------------------------------------------

Q1. Why use unordered_set for device ID validation?
Because device IDs must be unique, and unordered_set provides average O(1) insertion and lookup.

Q2. How do you reject duplicate device IDs?
Check the Boolean value returned by insert(). If it is false, the ID already exists.

Q3. What does insert() return?
A pair containing an iterator and a Boolean indicating whether insertion succeeded.

Q4. What is the difference between find() and erase()?
- find() checks whether an ID exists.
- erase() removes an ID.

Q5. What does erase() return?
For the key-based overload, it returns the number of elements removed. 
For a unique-key container, that is either 0 or 1.

Q6. Can two devices have the same ID in an unordered_set?
No. The container stores unique keys and rejects duplicate insertions.

Q7. What happens if we decommission an ID that doesn't exist?
erase() returns 0, and the program displays a not-found message.

Q8. Why not use vector for device registration?
A vector allows duplicate IDs and requires a linear search to check whether an ID already exists. 
An unordered set provides automatic uniqueness and average constant-time lookup.

Key takeaway: std::unordered_set is useful for unique ID validation. 
Its insert() return value helps detect duplicate registrations, 
find() checks registered devices, and erase() removes decommissioned devices.
*/