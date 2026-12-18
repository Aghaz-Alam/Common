/*
Problem 21: Employee Designation Mapping
File: 21_Multimap_Employee_Designation.cpp

Concepts: std::multimap, Duplicate Keys, insert(), find(), count(), equal_range().

Problem Statement
Create an employee designation management system using std::multimap.

Requirements
1. Store designation as the key and employee name as the value.
2. Allow multiple employees to share the same designation.
3. Search employees by designation.
4. Count employees belonging to a particular designation.
5. Display all employees under each designation.
6. Remove employees belonging to a specified designation.
*/

#include <iostream>
#include <map>
#include <string>
#include <utility>

int main()
{
    // Step 1: Create a multimap
    // Key   -> Designation
    // Value -> Employee Name

    std::multimap<std::string, std::string> employees;

    // Step 2: Insert employee records

    employees.insert(std::make_pair("Developer", "Rahul"));
    employees.insert(std::make_pair("Tester", "Priya"));
    employees.insert(std::make_pair("Developer", "Amit"));
    employees.insert(std::make_pair("Manager", "Sneha"));
    employees.insert(std::make_pair("Tester", "Kiran"));
    employees.insert(std::make_pair("Developer", "Arjun"));
    employees.insert(std::make_pair("Manager", "Neha"));

    // Step 3: Display all employees under each designation

    std::cout << "Employee Designation Mapping:\n";

    for (auto it = employees.begin(); it != employees.end(); ++it)
    {
        std::cout << "Designation: " << it->first
                  << " | Employee: " << it->second << '\n';
    }

    // Step 4: Search employees by designation

    std::string searchDesignation = "Developer";

    std::cout << "\nSearching employees with designation: "
              << searchDesignation << '\n';

    auto searchIt = employees.find(searchDesignation);

    if (searchIt != employees.end())
    {
        auto range = employees.equal_range(searchDesignation);

        for (auto it = range.first; it != range.second; ++it)
        {
            std::cout << it->second << '\n';
        }
    }
    else
    {
        std::cout << "No employees found for this designation.\n";
    }

    // Step 5: Count employees belonging to a designation

    std::string countDesignation = "Tester";

    std::size_t employeeCount = employees.count(countDesignation);

    std::cout << "\nNumber of employees with designation "
              << countDesignation << ": "
              << employeeCount << '\n';

    // Step 6: Remove all employees belonging to a designation

    std::string removeDesignation = "Manager";

    std::cout << "\nRemoving employees with designation: "
              << removeDesignation << '\n';

    std::size_t removedCount = employees.erase(removeDesignation);

    std::cout << "Employees removed: " << removedCount << '\n';

    // Step 7: Display remaining employee records

    std::cout << "\nEmployee records after removal:\n";

    for (auto it = employees.begin(); it != employees.end(); ++it)
    {
        std::cout << "Designation: " << it->first
                  << " | Employee: " << it->second << '\n';
    }

    return 0;
}
/*
Expected Output
Employee Designation Mapping:
Designation: Developer | Employee: Rahul
Designation: Developer | Employee: Amit
Designation: Developer | Employee: Arjun
Designation: Manager | Employee: Sneha
Designation: Manager | Employee: Neha
Designation: Tester | Employee: Priya
Designation: Tester | Employee: Kiran

Searching employees with designation: Developer
Rahul
Amit
Arjun

Number of employees with designation Tester: 2

Removing employees with designation: Manager
Employees removed: 2

Employee records after removal:
Designation: Developer | Employee: Rahul
Designation: Developer | Employee: Amit
Designation: Developer | Employee: Arjun
Designation: Tester | Employee: Priya
Designation: Tester | Employee: Kiran


Note: std::multimap sorts records by key. 
The relative order of employees sharing the same key should not be relied upon as an insertion-order 
guarantee.

-------------------------------------------
A. Declaring a multimap
std::multimap<std::string, std::string> employees;
- First std::string: key (employee designation).
- Second std::string: value (employee name).
- Multiple employees can have the same designation.

For example:
employees.insert(std::make_pair("Developer", "Rahul"));
employees.insert(std::make_pair("Developer", "Amit"));
employees.insert(std::make_pair("Developer", "Arjun"));

All three records are accepted because multimap allows duplicate keys.

-------------------------------------
B. find() — Search for a designation
auto searchIt = employees.find("Developer");

if (searchIt != employees.end())
{
    std::cout << searchIt->first << " " << searchIt->second;
}

find() returns an iterator to one matching element. 
If no matching key exists, it returns employees.end().

Important: find() does not return all employees with that designation. 
To retrieve all matching employees, use equal_range().

-------------------------------
C. equal_range() — Retrieve all matching employees
auto range = employees.equal_range("Developer");

for (auto it = range.first; it != range.second; ++it)
{
    std::cout << it->second << '\n';
}

equal_range() returns a pair of iterators:
Iterator	Meaning
range.first	Points to the first matching element
range.second	Points just after the last matching element

The range is [first, second), meaning the first iterator is included and the second is excluded.

---------------------------
D. count() — Count employees
std::size_t total = employees.count("Tester");

If two employees have the designation "Tester", count() returns 2.

Unlike a normal map, a multimap can return a count greater than one.

---------------------------
E. erase() — Remove all employees under a designation
std::size_t removed = employees.erase("Manager");

This removes every record whose key is "Manager".
erase(key) returns the number of elements removed. In this example, it returns 2.
Important: This removes all employees with that designation, not just one employee.

---------------------------

1. Why do we use multimap instead of map here?
Because multiple employees can have the same designation. 
A normal map does not allow duplicate keys, whereas multimap does.

2. Can we use operator[] with a multimap?
No. operator[] is not available in multimap. Use insert() or emplace() to add records.

3. What is the difference between find() and equal_range()?
- find() returns one matching element.
- equal_range() returns the complete range of matching elements.

4. What does count() return in a multimap?
It returns the total number of elements associated with the specified key.

5. Does erase(key) remove only one matching element?
No. It removes all elements with the specified key.

6. Are multimap elements stored in insertion order?
No. They are sorted according to their keys. 
Do not rely on insertion order for elements with equivalent keys.

Key point to remember: multimap is useful when one key needs to be associated with multiple values, 
such as one designation having multiple employees, one department having multiple students, 
or one category having multiple products.

*/