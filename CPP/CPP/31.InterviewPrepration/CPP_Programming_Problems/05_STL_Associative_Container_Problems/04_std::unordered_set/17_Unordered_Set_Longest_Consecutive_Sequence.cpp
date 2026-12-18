/*
Problem 17: Find the Longest Consecutive Sequence
File: 17_Unordered_Set_Longest_Consecutive_Sequence.cpp

Concepts: std::unordered_set, Hash Lookup, Searching, Sequence Processing.

Problem Statement
Find the longest consecutive sequence in an unsorted integer array.

Requirements
1. Create an unsorted integer vector.
2. Insert all elements into an unordered_set.
3. Identify the starting element of each consecutive sequence.
4. Count consecutive elements using set lookup.
5. Find the longest sequence.
6. Display the sequence and its length.
7. Handle duplicate values.
*/

#include <iostream>
#include <vector>
#include <unordered_set>
#include <limits>

int main()
{
    // Step 1: Create an unsorted vector with duplicate values
    std::vector<int> numbers = {
        100, 4, 200, 1, 3, 2, 2, 5, 101, 102, 103
    };

    // Step 2: Insert all elements into an unordered_set
    std::unordered_set<int> numberSet;

    for (int i = 0; i < static_cast<int>(numbers.size()); i++)
    {
        numberSet.insert(numbers[i]);
    }

    int longestLength = 0;
    int longestStart = 0;

    // Step 3: Identify the starting element of each sequence
    for (const auto& number : numberSet)
    {
        bool isStartingElement = false;

        if (number == std::numeric_limits<int>::min())
        {
            isStartingElement = true;
        }
        else if (numberSet.find(number - 1) == numberSet.end())
        {
            isStartingElement = true;
        }

        if (isStartingElement)
        {
            int currentNumber = number;
            int currentLength = 1;

            // Step 4: Count consecutive elements
            while (currentNumber != std::numeric_limits<int>::max() &&
                   numberSet.find(currentNumber + 1) != numberSet.end())
            {
                currentNumber++;
                currentLength++;
            }

            // Step 5: Update the longest sequence
            if (currentLength > longestLength)
            {
                longestLength = currentLength;
                longestStart = number;
            }
        }
    }

    // Step 6: Display original vector
    std::cout << "Original Vector: ";

    for (int i = 0; i < static_cast<int>(numbers.size()); i++)
    {
        std::cout << numbers[i] << " ";
    }

    // Step 7: Display the longest sequence
    std::cout << "\n\nLongest Consecutive Sequence: ";

    for (int i = 0; i < longestLength; i++)
    {
        std::cout << longestStart + i << " ";
    }

    std::cout << "\nSequence Length: " << longestLength << "\n";

    return 0;
}
/*
Expected output
Original Vector: 100 4 200 1 3 2 2 5 101 102 103

Longest Consecutive Sequence: 1 2 3 4 5
Sequence Length: 5
*/