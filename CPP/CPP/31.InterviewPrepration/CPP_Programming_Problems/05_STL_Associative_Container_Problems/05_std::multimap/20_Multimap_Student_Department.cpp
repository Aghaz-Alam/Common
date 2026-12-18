/*
Problem 20: Student Department Mapping
File: 20_Multimap_Student_Department.cpp

Concepts: std::multimap, Duplicate Keys, Key-Value Pairs, equal_range().

Problem Statement
Create a department management system where multiple students can belong to the same department.

Requirements
1. Create a multimap with department IDs as keys and student names as values.
2. Insert multiple students into the same department.
3. Display all department-student mappings.
4. Search for all students belonging to a specific department.
5. Use equal_range() to retrieve all matching records.
6. Display the number of students in each department.
*/

#include <iostream>
#include <map>
#include <string>
#include <utility>

int main()
{
    // Step 1: Create a multimap
    // Department ID -> Student Name
    std::multimap<int, std::string> departments;

    // Step 2: Insert multiple students into departments
    departments.insert({101, "Rahul"});
    departments.insert({101, "Amit"});
    departments.insert({101, "Priya"});

    departments.insert({102, "Sneha"});
    departments.insert({102, "Kiran"});

    departments.insert({103, "Arjun"});
    departments.insert({103, "Neha"});
    departments.insert({103, "Vikram"});

    // Step 3: Display all department-student mappings
    std::cout << "All Department-Student Mappings:\n";

    for (const auto& entry : departments)
    {
        std::cout << "Department " << entry.first << " -> " << entry.second << "\n";
    }

    // Step 4: Accept a department ID to search
    int searchDepartment;

    std::cout << "\nEnter Department ID to search: ";
    std::cin >> searchDepartment;

    // Step 5: Retrieve all matching records using equal_range()
    auto range = departments.equal_range(searchDepartment);

    std::cout << "\nStudents in Department " << searchDepartment << ":\n";

    int studentCount = 0;

    for (auto it = range.first; it != range.second; ++it)
    {
        std::cout << it->second << "\n";
        studentCount++;
    }

    if (studentCount == 0)
    {
        std::cout << "No students found in this department.\n";
    }
    else
    {
        std::cout << "Total Students: " << studentCount << "\n";
    }

    // Step 6: Display the number of students in each department
    std::cout << "\nStudent Count in Each Department:\n";

    for (auto it = departments.begin(); it != departments.end();)
    {
        int departmentID = it->first;

        auto departmentRange = departments.equal_range(departmentID);

        int count = 0;

        for (auto rangeIt = departmentRange.first;
             rangeIt != departmentRange.second;
             ++rangeIt)
        {
            count++;
        }

        std::cout << "Department " << departmentID << " -> " << count << " students\n";

        // Move to the next department's group
        it = departmentRange.second;
    }

    return 0;
}
/*
Expected Output
Sample input:
Enter Department ID to search: 101


Output:
All Department-Student Mappings:
Department 101 -> Rahul
Department 101 -> Amit
Department 101 -> Priya
Department 102 -> Sneha
Department 102 -> Kiran
Department 103 -> Arjun
Department 103 -> Neha
Department 103 -> Vikram

Enter Department ID to search: 101

Students in Department 101:
Rahul
Amit
Priya
Total Students: 3

Student Count in Each Department:
Department 101 -> 3 students
Department 102 -> 2 students
Department 103 -> 3 students

--------------------------------------------

Q1. What is std::multimap?
It is an associative container that stores sorted key-value pairs and allows duplicate keys.

Q2. What is the difference between map and multimap?
map allows only one element per key, whereas multimap allows multiple elements with the same key.

Q3. What is equal_range()?
It returns a pair of iterators representing all elements with a particular key.

Q4. What is the difference between find() and equal_range()?
- find() returns an iterator to one matching element.
- equal_range() returns the complete range of matching elements.

Q5. Why is operator[] unavailable in multimap?
Because multiple values can exist for the same key, so accessing one mapped value using 
operator[] would be ambiguous.

Q6. What does range.second represent?
It points to the position immediately after the last matching element. 
It is the exclusive end of the matching range.

Q7. Can we modify a student's name using a multimap iterator?
Yes. The key is constant, but the mapped value can be modified.

For example:
it->second = "NewName";

Q8. How can we count students belonging to one department directly?
Use:
departments.count(101);

This returns the number of records with key 101.

Key takeaway: std::multimap is useful when one key needs to be associated with multiple values. 
equal_range() retrieves all matching records, making it especially useful for grouping students 
by department.
*/
