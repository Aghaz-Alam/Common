/*
Problem 3: Employee Salary Management
File: 03_Map_Employee_Salary.cpp

Concepts: std::map, insert(), emplace(), find(), erase(), at().

Problem Statement
Create an employee salary management system using std::map.

Requirements
1. Store employee IDs as keys and salaries as values.
2. Insert employee records using both insert() and emplace().
3. Search for an employee using find().
4. Access salary using at().
5. Update an employee's salary.
6. Remove an employee record.
7. Display all employee records.
*/


/*
Problem 3: Employee Salary Management
File: 03_Map_Employee_Salary.cpp

Concepts:
std::map, insert(), emplace(), find(), erase(), at()
*/

#include <iostream>
#include <map>

int main() {
    // 1. Create a map to store Employee ID and Salary
    std::map<int, double> employeeSalary;

    // 2. Insert employee records using insert()
    employeeSalary.insert({1001, 45000.0});
    employeeSalary.insert({1002, 55000.0});

    // 3. Insert employee records using emplace()
    employeeSalary.emplace(1003, 60000.0);
    employeeSalary.emplace(1004, 65000.0);
    employeeSalary.emplace(1005, 70000.0);

    // 4. Display all employee records
    std::cout << "Employee Salary Records:\n";

    for (const auto& employee : employeeSalary) {
        std::cout << "Employee ID: " << employee.first
                  << ", Salary: " << employee.second << '\n';
    }

    // 5. Search for an employee using find()
    int searchID = 1003;

    auto it = employeeSalary.find(searchID);

    std::cout << "\nSearching for Employee ID: "
              << searchID << '\n';

    if (it != employeeSalary.end()) {
        std::cout << "Employee found!\n";
        std::cout << "Salary: " << it->second << '\n';
    } else {
        std::cout << "Employee not found!\n";
    }

    // 6. Access salary using at()
    int accessID = 1002;

    try {
        std::cout << "\nSalary of Employee "
                  << accessID << ": "
                  << employeeSalary.at(accessID) << '\n';
    } catch (const std::out_of_range& e) {
        std::cout << "Employee ID not found!\n";
    }

    // 7. Update employee salary
    int updateID = 1004;
    double newSalary = 75000.0;

    it = employeeSalary.find(updateID);

    if (it != employeeSalary.end()) {
        it->second = newSalary;

        std::cout << "\nSalary updated for Employee ID: "
                  << updateID << '\n';
    } else {
        std::cout << "\nEmployee ID not found. Update failed.\n";
    }

    // 8. Remove an employee record
    int removeID = 1001;

    size_t removed = employeeSalary.erase(removeID);

    if (removed > 0) {
        std::cout << "\nEmployee ID " << removeID
                  << " removed successfully.\n";
    } else {
        std::cout << "\nEmployee ID " << removeID
                  << " not found.\n";
    }

    // 9. Display final employee records
    std::cout << "\nUpdated Employee Salary Records:\n";

    for (const auto& employee : employeeSalary) {
        std::cout << "Employee ID: " << employee.first
                  << ", Salary: " << employee.second << '\n';
    }

    std::cout << "\nTotal Employees: "
              << employeeSalary.size() << '\n';

    return 0;
}
/*
Employee Salary Records:
Employee ID: 1001, Salary: 45000
Employee ID: 1002, Salary: 55000
Employee ID: 1003, Salary: 60000
Employee ID: 1004, Salary: 65000
Employee ID: 1005, Salary: 70000

Searching for Employee ID: 1003
Employee found!
Salary: 60000

Salary of Employee 1002: 55000

Salary updated for Employee ID: 1004

Employee ID 1001 removed successfully.

Updated Employee Salary Records:
Employee ID: 1002, Salary: 55000
Employee ID: 1003, Salary: 60000
Employee ID: 1004, Salary: 75000
Employee ID: 1005, Salary: 70000

Total Employees: 4


------------------------------------------
A. What is std::map?
std::map stores data as key-value pairs.
std::map<int, double> employeeSalary;

- int represents Employee ID (key).
- double represents Employee Salary (value).
Each employee ID must be unique. The map automatically maintains IDs in ascending order.


-------------------------------------------------
B. Difference between insert() and emplace()
Both functions insert elements into a map, but they differ in how the element is constructed.

Using insert()
employeeSalary.insert({1001, 45000.0});

We provide an already-formed key-value pair for insertion.
Using emplace()
employeeSalary.emplace(1002, 55000.0);

We provide the key and value as arguments, and the container constructs the element in place.
For simple types such as int and double, the practical performance difference is usually 
negligible.

Important: If the key already exists, neither insert() nor emplace() overwrites its 
existing value.


-------------------------------------------------
C. How does find() work?
auto it = employeeSalary.find(1003);

- Searches for employee ID 1003.
- Returns an iterator pointing to the matching key-value pair if found.
- Returns employeeSalary.end() if not found.
Check the result:
if (it != employeeSalary.end()) {
    std::cout << it->second;
}

Here, it->second accesses the employee's salary.


-------------------------------------------------
D. How does at() work?
employeeSalary.at(1002);

at() accesses the value associated with an existing key.

Example:
double salary = employeeSalary.at(1002);

Important difference between at() and []:
at()	operator[]
Accesses an existing key	Accesses or inserts a key
Does not insert missing keys	Inserts missing keys
Throws std::out_of_range if key is absent. Creates a default-initialized value if key is absent

For example:
employeeSalary.at(9999);  // Throws exception if absent
employeeSalary[9999];     // Inserts key 9999 with value 0.0


-------------------------------------------------
E. How do we update an employee's salary?
auto it = employeeSalary.find(1004);

if (it != employeeSalary.end()) {
    it->second = 75000.0;
}

We modify second because it represents the mapped value (salary).

The key (first) cannot be modified through a map iterator.
F. How does erase() work?
employeeSalary.erase(1001);

This removes the employee record with ID 1001.

It returns:
- 1 if the record was removed.
- 0 if the ID was not found.

-------------------------------------------------
G. How do we display all records?
for (const auto& employee : employeeSalary) {
    std::cout << employee.first << " "
              << employee.second << '\n';
}

- first gives Employee ID.
- second gives Salary.
- const auto& avoids copying and prevents modification during iteration.
*/