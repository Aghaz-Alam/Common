/*
Problem 10: Character Position Mapping
File: 10_Unordered_Map_Character_Position.cpp

Concepts: std::unordered_map, Key-Value Mapping, Vectors, String Processing.

Problem Statement
Create a program that stores the positions of characters appearing in a string.

Requirements
1. Accept a string.
2. Store each character as a key.
3. Store all positions where that character occurs.
4. Display the positions of a specified character.
5. Display all character-position mappings.
6. Demonstrate how a key can map to multiple values using std::vector<int>.
*/

#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>

int main()
{
    std::string input;
    char searchCharacter;

    // Step 1: Accept a string
    std::cout << "Enter a string: ";
    std::getline(std::cin, input);

    // Step 2: Create an unordered_map
    // Character -> All positions where it occurs
    std::unordered_map<char, std::vector<int>> charPositions;

    // Step 3: Store character positions
    for (int i = 0; i < static_cast<int>(input.length()); i++)
    {
        charPositions[input[i]].push_back(i);
    }

    // Step 4: Accept the character to search
    std::cout << "Enter a character to search: ";
    std::cin >> searchCharacter;

    // Step 5: Display positions of the specified character
    auto it = charPositions.find(searchCharacter);

    if (it != charPositions.end())
    {
        std::cout << "Positions of '" << searchCharacter << "': ";

        for (int i = 0; i < static_cast<int>(it->second.size()); i++)
        {
            std::cout << it->second[i] << " ";
        }

        std::cout << "\n";
    }
    else
    {
        std::cout << "Character '" << searchCharacter
                  << "' not found in the string.\n";
    }

    // Step 6: Display all character-position mappings
    std::cout << "\nAll Character-Position Mappings:\n";

    for (const auto& entry : charPositions)
    {
        std::cout << "'" << entry.first << "' -> ";

        for (int i = 0; i < static_cast<int>(entry.second.size()); i++)
        {
            std::cout << entry.second[i] << " ";
        }

        std::cout << "\n";
    }

    return 0;
}
/*
Sample Input and Output

Input:
Enter a string: programming
Enter a character to search: r

Output:
Positions of 'r': 1 4

All Character-Position Mappings:
'g' -> 3 10
'a' -> 5
'm' -> 6 7
'o' -> 2
'n' -> 9
'i' -> 8
'p' -> 0
'r' -> 1 4


------------------------------------

Q1. Why do we use unordered_map<char, vector<int>>?
Because each character is a unique key, but it can occur at multiple positions. 
The vector stores all those positions.

Q2. What happens if the same character appears again?
The existing vector is accessed, and the new position is appended using push_back().

Q3. What is the difference between entry.first and entry.second?
- entry.first gives the character key.
- entry.second gives the vector of positions.

Q4. What happens if the searched character doesn't exist?
find() returns end(), and the program displays a not-found message.

Q5. Why use find() instead of operator[] for searching?
find() checks whether a key exists without inserting anything. 
Using operator[] for a missing key would create a new entry.

Q6. Are character positions zero-based or one-based?
This program uses zero-based indexing. The first character is at index 0.

Q7. Can we use unordered_map<char, int> instead?
Yes, but it would store only one integer position per character. 
It would not satisfy the requirement to store every occurrence.
*/