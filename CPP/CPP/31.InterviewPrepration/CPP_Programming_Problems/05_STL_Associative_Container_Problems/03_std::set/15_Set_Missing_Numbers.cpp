/*
Problem 15: Find Missing Numbers in a Sequence
File: 15_Set_Missing_Numbers.cpp

Concepts: std::set, Searching, Iteration, Integer Sequences.

Problem Statement
Find missing numbers from a given integer sequence using std::set.

Requirements
1. Create a vector containing numbers within a defined range.
2. Insert the values into a set.
3. Accept the minimum and maximum range.
4. Identify numbers missing from the sequence.
5. Display all missing numbers.
6. Handle a sequence containing duplicate values.
*/

#include <iostream>
#include <vector>
#include <set>

int main()
{
    // Step 1: Create a vector containing numbers with gaps and duplicates
    std::vector<int> numbers = {
        1, 2, 3, 5, 5, 7, 9, 10, 10
    };

    // Step 2: Insert vector elements into a set
    std::set<int> numberSet;

    for (int i = 0; i < static_cast<int>(numbers.size()); i++)
    {
        numberSet.insert(numbers[i]);
    }

    // Step 3: Accept minimum and maximum range
    int minValue, maxValue;

    std::cout << "Enter minimum value: ";
    std::cin >> minValue;

    std::cout << "Enter maximum value: ";
    std::cin >> maxValue;

    // Step 4: Validate the range
    if (minValue > maxValue)
    {
        std::cout << "Invalid range. Minimum must be less than or equal to maximum.\n";
        return 0;
    }

    // Step 5: Find missing numbers
    bool found = false;

    std::cout << "Missing Numbers: ";

    for (int i = minValue; i <= maxValue; i++)
    {
        if (numberSet.find(i) == numberSet.end())
        {
            std::cout << i << " ";
            found = true;
        }
    }

    // Step 6: Handle the case where no numbers are missing
    if (!found)
    {
        std::cout << "No missing numbers found.";
    }

    std::cout << "\n";

    return 0;
}
/*
Sample Input and Output
Input:
Enter minimum value: 1
Enter maximum value: 10

Output:
Missing Numbers: 4 6 8
*/