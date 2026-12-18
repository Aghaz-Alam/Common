/*
Problem 18: Check Whether Two Arrays Are Disjoint
File: 18_Unordered_Set_Disjoint_Arrays.cpp

Concepts: std::unordered_set, find(), Set Membership, Array Processing.

Problem Statement
Determine whether two integer arrays have any common elements.

Requirements
1. Create two integer vectors.
2. Insert elements from the first vector into an unordered_set.
3. Traverse the second vector.
4. Search for each element in the set.
5. If any common element exists, report that the arrays are not disjoint.
6. Otherwise, report that the arrays are disjoint.
*/

#include <iostream>
#include <vector>
#include <unordered_set>

int main()
{
    // Step 1: Create two integer vectors
    std::vector<int> first = {
        10, 20, 30, 40, 50
    };

    std::vector<int> second = {
        60, 70, 80, 30, 90
    };

    // Step 2: Insert first vector elements into unordered_set
    std::unordered_set<int> firstSet;

    for (int i = 0; i < static_cast<int>(first.size()); i++)
    {
        firstSet.insert(first[i]);
    }

    // Step 3: Check whether the arrays have common elements
    bool isDisjoint = true;

    for (int i = 0; i < static_cast<int>(second.size()); i++)
    {
        // Search for the current element in the first set
        if (firstSet.find(second[i]) != firstSet.end())
        {
            isDisjoint = false;
            break;
        }
    }

    // Step 4: Display both vectors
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

    // Step 5: Display the result
    std::cout << "\n\n";

    if (isDisjoint)
    {
        std::cout << "The arrays are DISJOINT.\n";
        std::cout << "No common elements found.\n";
    }
    else
    {
        std::cout << "The arrays are NOT DISJOINT.\n";
        std::cout << "Common elements exist.\n";
    }

    return 0;
}
/*
Expected Output
First Vector: 10 20 30 40 50
Second Vector: 60 70 80 30 90

The arrays are NOT DISJOINT.
Common elements exist.


Here, 30 is present in both vectors. Therefore, the arrays are not disjoint.

------------------------------------------

Q1. What are disjoint arrays?
Two arrays are disjoint if they do not contain any common elements.

Q2. Why do we use unordered_set?
It provides efficient average O(1) lookup, making it suitable for checking whether 
an element exists.

Q3. Why do we insert only the first vector into the set?
This allows us to search every element of the second vector against the first vector efficiently.

Q4. Why do we use break?
Once one common element is found, we already know the arrays are not disjoint. 
Checking the remaining elements is unnecessary.

Q5. What does find() return when an element is not found?
It returns the container's end() iterator.

Q6. What happens if one of the vectors is empty?
The arrays are disjoint because there cannot be any common element.

Q7. Does the presence of duplicate values affect the result?
No. Disjointness depends only on whether at least one value appears in both arrays. 
Duplicates within an individual array do not change the result.

Q8. What is the difference between set and unordered_set for this problem?
Both can solve the problem. unordered_set provides average O(1) lookup, 
while set provides O(log n) lookup and maintains sorted order.
*/