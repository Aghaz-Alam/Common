/*
Problem 6: Employee ID Lookup System
File: 06_Unordered_Map_Employee_Lookup.cpp

Concepts: std::unordered_map, Hashing, Key Lookup, Insertion, Searching.

Problem Statement
Create an employee lookup system using std::unordered_map.

Requirements
1. Store employee IDs and employee names.
2. Insert at least five employee records.
3. Search for an employee using their ID.
4. Update employee details.
5. Remove an employee record.
6. Display all employee records.
7. Demonstrate that iteration order is not guaranteed to be sorted.
*/

#include <iostream>
#include <unordered_map>
#include <string>

int main() {

    // 1. Create an unordered_map to store Employee ID and Name
    std::unordered_map<int, std::string> employees;

    // 2. Insert five employee records
    employees.insert({1005, "David"});
    employees.insert({1002, "Alice"});
    employees.insert({1004, "Charlie"});
    employees.emplace(1001, "John");
    employees.emplace(1003, "Bob");

    // 3. Display all employee records
    std::cout << "Employee Records:\n";

    for (const auto& employee : employees) {
        std::cout << "Employee ID: " << employee.first
                  << ", Name: " << employee.second << '\n';
    }

    // 4. Search for an employee using ID
    int searchID = 1003;

    auto it = employees.find(searchID);

    std::cout << "\nSearching for Employee ID: "
              << searchID << '\n';

    if (it != employees.end()) {
        std::cout << "Employee found!\n";
        std::cout << "Employee Name: " << it->second << '\n';
    } else {
        std::cout << "Employee not found!\n";
    }

    // 5. Update employee details
    int updateID = 1002;
    std::string newName = "Alice Johnson";

    it = employees.find(updateID);

    if (it != employees.end()) {
        it->second = newName;

        std::cout << "\nEmployee details updated successfully.\n";
    } else {
        std::cout << "\nEmployee ID not found. Update failed.\n";
    }

    // 6. Remove an employee record
    int removeID = 1004;

    size_t removed = employees.erase(removeID);

    if (removed > 0) {
        std::cout << "\nEmployee ID " << removeID
                  << " removed successfully.\n";
    } else {
        std::cout << "\nEmployee ID " << removeID
                  << " not found.\n";
    }

    // 7. Display final employee records
    std::cout << "\nUpdated Employee Records:\n";

    for (const auto& employee : employees) {
        std::cout << "Employee ID: " << employee.first
                  << ", Name: " << employee.second << '\n';
    }

    // 8. Display total number of employees
    std::cout << "\nTotal Employees: "
              << employees.size() << '\n';

    return 0;
}

/*
Note:
std::unordered_map does not guarantee sorted iteration order.
The displayed order may differ across implementations or executions.

Expected Output
Important: The following is an illustrative output. 
Your actual iteration order may be different because std::unordered_map does not guarantee 
sorted order.

Employee Records:
Employee ID: 1003, Name: Bob
Employee ID: 1001, Name: John
Employee ID: 1004, Name: Charlie
Employee ID: 1002, Name: Alice
Employee ID: 1005, Name: David

Searching for Employee ID: 1003
Employee found!
Employee Name: Bob

Employee details updated successfully.

Employee ID 1004 removed successfully.

Updated Employee Records:
Employee ID: 1003, Name: Bob
Employee ID: 1001, Name: John
Employee ID: 1002, Name: Alice Johnson
Employee ID: 1005, Name: David

Total Employees: 4
*/