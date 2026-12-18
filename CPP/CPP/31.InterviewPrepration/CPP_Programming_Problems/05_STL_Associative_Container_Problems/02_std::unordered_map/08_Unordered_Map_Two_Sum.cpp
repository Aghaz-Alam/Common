/*
Problem 8: Two Sum Problem
File: 08_Unordered_Map_Two_Sum.cpp

Concepts: std::unordered_map, Hash Lookup, Complement Search, Array Processing.

Problem Statement
Given an integer array and a target value, find two elements whose sum equals the target.

Requirements
1. Create an integer vector.
2. Accept or define a target sum.
3. Use std::unordered_map to store previously visited values and their indices.
4. Calculate the complement for each element.
5. Search for the complement in the map.
6. Display the indices and values of the two elements.
7. If no valid pair exists, display an appropriate message.
*/

#include <iostream>
#include <vector>
#include <unordered_map>

int main() {

    // 1. Create an integer vector
    std::vector<int> numbers = {2, 7, 11, 15, 3, 6};

    // 2. Define the target sum
    int target = 9;

    // 3. Store previously visited values and their indices
    std::unordered_map<int, int> visited;

    bool found = false;

    std::cout << "Array Elements: ";

    for (int num : numbers) {
        std::cout << num << " ";
    }

    std::cout << "\nTarget Sum: " << target << '\n';

    // 4. Traverse the vector
    for (int i = 0; i < static_cast<int>(numbers.size()); i++) {

        int current = numbers[i];

        // 5. Calculate the complement
        int complement = target - current;

        // 6. Search for the complement in the map
        auto it = visited.find(complement);

        if (it != visited.end()) {

            std::cout << "\nPair Found!\n";

            std::cout << "Index 1: " << it->second << ", Value: " << it->first << '\n';

            std::cout << "Index 2: " << i << ", Value: " << current << '\n';

            found = true;
            break;
        }

        // Store current value and its index
        visited[current] = i;
    }

    // 7. Handle the case where no pair exists
    if (!found) {
        std::cout << "\nNo valid pair found.\n";
    }

    return 0;
}

/*
Test Cases:

Test Case 1:
Vector: {2, 7, 11, 15}
Target: 9
Output: Indices 0 and 1, Values 2 and 7

Test Case 2:
Vector: {3, 2, 4}
Target: 6
Output: Indices 1 and 2, Values 2 and 4

Test Case 3:
Vector: {3, 3}
Target: 6
Output: Indices 0 and 1, Values 3 and 3

Test Case 4:
Vector: {1, 2, 3, 4}
Target: 10
Output: No valid pair found.


-----------------------------
Expected Output
For the vector {2, 7, 11, 15, 3, 6} and target 9:
Array Elements: 2 7 11 15 3 6
Target Sum: 9

Pair Found!
Index 1: 0, Value: 2
Index 2: 1, Value: 7
*/