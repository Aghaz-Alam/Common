/*
Problem 7: Duplicate Element Frequency Counter
File: 07_Unordered_Map_Duplicate_Frequency.cpp

Concepts: std::unordered_map, Frequency Counting, Hashing, Duplicate Detection.

Problem Statement
Find duplicate elements in an integer vector using std::unordered_map.

Requirements
1. Create a vector containing duplicate integers.
2. Count the frequency of each element.
3. Display elements that occur more than once.
4. Display the frequency of every duplicate element.
5. Display the total number of distinct elements.
6. Explain why unordered_map does not guarantee sorted output.
*/

#include <iostream>
#include <vector>
#include <unordered_map>

int main() {

    // 1. Create a vector containing duplicate integers
    std::vector<int> numbers = {
        10, 20, 30, 10, 40, 20, 50, 30, 10, 60, 20
    };

    // 2. Create an unordered_map to store element frequencies
    std::unordered_map<int, int> frequency;

    // 3. Count the frequency of each element
    for (int num : numbers) {
        frequency[num]++;
    }

    // Display original vector
    std::cout << "Original Vector:\n";

    for (int num : numbers) {
        std::cout << num << " ";
    }

    std::cout << "\n";

    // 4. Display duplicate elements and their frequencies
    std::cout << "\nDuplicate Elements and Their Frequencies:\n";

    bool duplicateFound = false;

    for (const auto& element : frequency) {
        if (element.second > 1) {
           std::cout << "Element: " << element.first << ", Frequency: " << element.second << '\n';
           duplicateFound = true;
        }
    }

    if (!duplicateFound) {
        std::cout << "No duplicate elements found.\n";
    }

    // 5. Display total number of distinct elements
    std::cout << "\nTotal Distinct Elements: " << frequency.size() << '\n';

    return 0;
}
/*
Expected Output:
Original Vector:
10 20 30 10 40 20 50 30 10 60 20

Duplicate Elements and Their Frequencies:
Element: 30, Frequency: 2
Element: 20, Frequency: 3
Element: 10, Frequency: 3

Total Distinct Elements: 6
*/