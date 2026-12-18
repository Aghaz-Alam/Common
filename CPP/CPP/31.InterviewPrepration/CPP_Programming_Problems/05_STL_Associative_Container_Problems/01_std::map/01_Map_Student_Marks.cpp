/*
Problem 1: Student Marks Management
File: 01_Map_Student_Marks.cpp

Concepts: std::map, Key-Value Pairs, Insertion, Access, Iteration.

Problem Statement
Create a student marks management system using std::map.

Requirements
1. Create a std::map<int, int> to store student IDs and marks.
2. Insert at least five student records.
3. Display all student IDs and marks in ascending order of student ID.
4. Search for a student using their ID.
5. Update the marks of an existing student.
6. Remove a student record using their ID.
7. Display the total number of student records.
*/

/*
Problem 1: Student Marks Management
File: 01_Map_Student_Marks.cpp

Concepts:
std::map, Key-Value Pairs, Insertion,
Access, Iteration, Searching, Updating, Deletion
*/

#include <iostream>
#include <map>
#include <algorithm>

int main() {
    // Create a map to store student ID and marks
    std::map<int, int> studentMarks;

    // 1. Insert five student records
    studentMarks.insert({105, 85});
    studentMarks.insert({102, 90});
    studentMarks.insert({104, 78});
    studentMarks.insert({101, 95});
    studentMarks.insert({103, 88});

    // 2. Display all student records
    std::cout << "Student Records:\n";

    for (const auto& student : studentMarks) {
        std::cout << "Student ID: " << student.first << ", Marks: " << student.second << '\n';
    }

    // 3. Search for a student using ID
    int searchID = 103;

    auto it = studentMarks.find(searchID);

    std::cout << "\nSearching for Student ID: " << searchID << '\n';

    if (it != studentMarks.end()) {
        std::cout << "Student found!\n";
        std::cout << "Marks: " << it->second << '\n';
    } else {
        std::cout << "Student not found!\n";
    }

    // 4. Update marks of an existing student
    int updateID = 102;
    int newMarks = 96;

    it = studentMarks.find(updateID);

    if (it != studentMarks.end()) {
        it->second = newMarks;

        std::cout << "\nMarks updated for Student ID: " << updateID << '\n';
    } else {
        std::cout << "\nStudent ID not found. Update failed.\n";
    }

    // 5. Remove a student record
    int removeID = 104;

    size_t removed = studentMarks.erase(removeID);

    if (removed > 0) {
        std::cout << "\nStudent ID " << removeID << " removed successfully.\n";
    } else {
        std::cout << "\nStudent ID " << removeID << " not found.\n";
    }

    // 6. Display updated student records
    std::cout << "\nUpdated Student Records:\n";

    for (const auto& student : studentMarks) {
        std::cout << "Student ID: " << student.first << ", Marks: " << student.second << '\n';
    }

    // 7. Display total number of records
    std::cout << "\nTotal Student Records: " << studentMarks.size() << '\n';

    return 0;
}
/*
Student Records:
Student ID: 101, Marks: 95
Student ID: 102, Marks: 90
Student ID: 103, Marks: 88
Student ID: 104, Marks: 78
Student ID: 105, Marks: 85

Searching for Student ID: 103
Student found!
Marks: 88

Marks updated for Student ID: 102

Student ID 104 removed successfully.

Updated Student Records:
Student ID: 101, Marks: 95
Student ID: 102, Marks: 96
Student ID: 103, Marks: 88
Student ID: 105, Marks: 85

Total Student Records: 4
*/