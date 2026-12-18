/*
Problem 12: Find Common Elements Between Two Arrays
File: 12_Set_Common_Elements.cpp

Concepts: std::set, find(), insert(), Set Intersection.

Problem Statement
Find common unique elements between two integer arrays using std::set.

Requirements
1. Create two integer vectors containing common and different elements.
2. Insert the first vector's elements into a set.
3. Traverse the second vector.
4. Check whether each element exists in the set.
5. Store common elements in another set.
6. Display common elements without duplicates.
*/

#include <iostream>
#include <vector>
#include <set>

int main()
{
    // Step 1: Create two vectors
    std::vector<int> first = {
        10, 20, 30, 40, 50, 20
    };

    std::vector<int> second = {
        30, 40, 60, 70, 20, 40, 80
    };

    // Step 2: Create a set for the first vector
    std::set<int> firstSet;

    // Step 3: Insert first vector elements into the set
    for (int i = 0; i < static_cast<int>(first.size()); i++)
    {
        firstSet.insert(first[i]);
    }

    // Step 4: Create another set for common elements
    std::set<int> commonElements;

    // Step 5: Traverse the second vector
    for (int i = 0; i < static_cast<int>(second.size()); i++)
    {
        // Check whether the element exists in the first set
        auto it = firstSet.find(second[i]);

        if (it != firstSet.end())
        {
            // Store the common element
            commonElements.insert(second[i]);
        }
    }

    // Step 6: Display both vectors
    std::cout << "First Vector: ";

    for (int i = 0; i < static_cast<int>(first.size()); i++)
    {
        std::cout << first[i] << " ";
    }

    std::cout << "\nSecond Vector: ";

    for (int i = 0; i < static_cast<int>(second.size()); i++)
    {
        std::cout << second[i] << " ";
    }

    // Step 7: Display common unique elements
    std::cout << "\n\nCommon Unique Elements: ";

    if (commonElements.empty())
    {
        std::cout << "No common elements found.";
    }
    else
    {
        for (const auto& element : commonElements)
        {
            std::cout << element << " ";
        }
    }

    std::cout << "\nTotal Common Elements: " << commonElements.size();

    return 0;
}
/*
Expected Output
First Vector: 10 20 30 40 50 20
Second Vector: 30 40 60 70 20 40 80

Common Unique Elements: 20 30 40
Total Common Elements: 3


------------------------------------

Q1. What is the purpose of the first set?
It stores unique elements from the first vector and allows efficient searching.

Q2. Why do we use find()?
To check whether an element from the second vector exists in the first set.

Q3. Why do we use a second set?
To store common elements without duplicates and maintain them in ascending order.

Q4. What does find() return if an element is not found?
It returns the container's end() iterator.

Q5. What is set intersection?
It is the operation of finding elements that are present in both sets.

Q6. What happens if there are no common elements?
The commonElements set remains empty, and the program displays No common elements found.

Q7. What is the difference between set and vector when storing common elements?
A vector allows duplicates and maintains insertion order. 
A set automatically removes duplicates and maintains sorted order.
*/