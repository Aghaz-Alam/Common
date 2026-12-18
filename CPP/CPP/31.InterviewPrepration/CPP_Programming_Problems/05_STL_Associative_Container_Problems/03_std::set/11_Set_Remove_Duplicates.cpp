/*
Problem 11: Remove Duplicate Elements
File: 11_Set_Remove_Duplicates.cpp

Concepts: std::set, Unique Elements, Sorted Storage, Insertion.

Problem Statement
Remove duplicate elements from an integer vector using std::set.

Requirements
1. Create a vector containing duplicate integers.
2. Insert all elements into a std::set.
3. Remove duplicate values automatically.
4. Display the elements in ascending order.
5. Compare the original vector size with the set size.
6. Demonstrate that inserting an existing element does not create another entry.
*/

#include <iostream>
#include <vector>
#include <set>

int main()
{
    // Step 1: Create a vector containing duplicate integers
    std::vector<int> numbers = {
        50, 20, 40, 10, 30, 20, 50, 10, 60, 40
    };

    // Step 2: Create a set
    std::set<int> uniqueNumbers;

    // Step 3: Insert all vector elements into the set
    for (int i = 0; i < static_cast<int>(numbers.size()); i++)
    {
        uniqueNumbers.insert(numbers[i]);
    }

    // Step 4: Display original vector
    std::cout << "Original Vector: ";

    for (int i = 0; i < static_cast<int>(numbers.size()); i++)
    {
        std::cout << numbers[i] << " ";
    }

    // Step 5: Display unique elements in ascending order
    std::cout << "\nUnique Elements: ";

    for (const auto& element : uniqueNumbers)
    {
        std::cout << element << " ";
    }

    // Step 6: Compare vector size and set size
    std::cout << "\n\nOriginal Vector Size: " << numbers.size();
    std::cout << "\nSet Size: " << uniqueNumbers.size();

    std::cout << "\nDuplicate Elements Removed: " << numbers.size() - uniqueNumbers.size();

    // Step 7: Demonstrate inserting an existing element
    std::cout << "\n\nInserting existing element 20 again...\n";

    std::pair<std::set<int>::iterator, bool> result = uniqueNumbers.insert(20);

    if (result.second)
    {
        std::cout << "Element inserted successfully.\n";
    }
    else
    {
        std::cout << "Element already exists. No new entry created.\n";
    }

    std::cout << "Set Size After Insertion: " << uniqueNumbers.size();

    return 0;
}

/*
Expected Output
Original Vector: 50 20 40 10 30 20 50 10 60 40
Unique Elements: 10 20 30 40 50 60

Original Vector Size: 10
Set Size: 6
Duplicate Elements Removed: 4

Inserting existing element 20 again...
Element already exists. No new entry created.
Set Size After Insertion: 6

----------------------------------------------

Q1. What is std::set?
std::set is an associative container that stores unique elements in sorted order.

Q2. How does a set remove duplicates automatically?
Before inserting an element, the set checks whether an equivalent key already exists. 
If it does, no new element is inserted.

Q3. Does std::set maintain insertion order?
No. It maintains sorted order, not insertion order.

Q4. What does insert() return in a set?
It returns a pair containing an iterator and a Boolean value indicating 
whether the insertion was successful.

Q5. What is the difference between set and unordered_set?
- set stores unique elements in sorted order.
- unordered_set stores unique elements without a guaranteed iteration order.

Q6. Can we modify an existing set element using an iterator?
No. Set elements are treated as constant because changing an element could violate the 
ordering of the set. 
To change a value, erase the old element and insert the new one.

Q7. Why use a set instead of manually checking duplicates in a vector?
A set automatically handles uniqueness and sorting. 
Its insertion and search operations take O(log n) time.
*/