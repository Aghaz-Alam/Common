/*
Problem 16: Duplicate Detection in an Array
File: 16_Unordered_Set_Duplicate_Detection.cpp

Concepts: std::unordered_set, Hashing, insert(), find(), Duplicate Detection.

Problem Statement
Detect duplicate elements in an integer array using std::unordered_set.

Requirements
1. Create an integer vector containing duplicate values.
2. Insert elements into an unordered_set.
3. Check whether an element already exists before inserting it.
4. Display duplicate elements.
5. Display the total number of unique elements.
6. Compare the result with std::set.
*/

#include <iostream>
#include <vector>
#include <unordered_set>
#include <set>

int main()
{
    // Step 1: Create a vector containing duplicate values
    std::vector<int> numbers = {
        10, 20, 30, 40, 20, 50, 10, 60, 30, 20
    };

    // Step 2: Create an unordered_set
    std::unordered_set<int> uniqueNumbers;

    // Step 3: Create a set to store duplicate elements
    std::unordered_set<int> duplicateNumbers;

    // Step 4: Check and insert elements
    for (int i = 0; i < static_cast<int>(numbers.size()); i++)
    {
        auto result = uniqueNumbers.insert(numbers[i]);

        if (!result.second)
        {
            duplicateNumbers.insert(numbers[i]);
        }
    }

    // Step 5: Display original vector
    std::cout << "Original Vector: ";

    for (int i = 0; i < static_cast<int>(numbers.size()); i++)
    {
        std::cout << numbers[i] << " ";
    }

    // Step 6: Display duplicate elements
    std::cout << "\n\nDuplicate Elements: ";

    if (duplicateNumbers.empty())
    {
        std::cout << "No duplicates found.";
    }
    else
    {
        for (const auto& element : duplicateNumbers)
        {
            std::cout << element << " ";
        }
    }

    // Step 7: Display unique elements count
    std::cout << "\nTotal Unique Elements (unordered_set): " << uniqueNumbers.size();

    // Step 8: Compare with std::set
    std::set<int> sortedUniqueNumbers;

    for (int i = 0; i < static_cast<int>(numbers.size()); i++)
    {
        sortedUniqueNumbers.insert(numbers[i]);
    }

    std::cout << "\nTotal Unique Elements (set): " << sortedUniqueNumbers.size();

    // Display unique elements from set
    std::cout << "\nUnique Elements in Sorted Order: ";

    for (const auto& element : sortedUniqueNumbers)
    {
        std::cout << element << " ";
    }

    return 0;
}
/*
Expected Output
Original Vector: 10 20 30 40 20 50 10 60 30 20

Duplicate Elements: 20 10 30
Total Unique Elements (unordered_set): 6
Total Unique Elements (set): 6
Unique Elements in Sorted Order: 10 20 30 40 50 60

The order of duplicate elements displayed by unordered_set may vary. 
The sorted set output is always in ascending order.

--------------------------------------------------

Q1. What is std::unordered_set?
It is an associative container that stores unique elements using hashing.

Q2. How does insert() help detect duplicates?
It returns a pair. The Boolean value is true when insertion succeeds and false 
when the element already exists.

Q3. Why do we use !result.second?
It checks whether insertion failed. 
In this program, that means the element is already present and is a duplicate.

Q4. What is hashing?
Hashing converts a value into a hash code, which helps determine 
where the value is stored in the hash table.

Q5. What is a hash collision?
A collision occurs when different values produce the same hash value or map to the same bucket. 
The container handles collisions internally.

Q6. Why is unordered_set generally faster than set for searching?
unordered_set provides average O(1) lookup, whereas set provides O(log n) lookup.

Q7. Does unordered_set maintain insertion order?
No. Its iteration order is unspecified. It does not guarantee insertion order or sorted order.

Q8. Why do we need a separate duplicateNumbers container?
To store each duplicated value only once, even if it appears many times in the original vector.
*/