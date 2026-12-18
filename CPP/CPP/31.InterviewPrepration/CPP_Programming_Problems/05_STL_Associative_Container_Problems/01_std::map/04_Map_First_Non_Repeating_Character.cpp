/*
Problem 4: First Non-Repeating Character
File: 04_Map_First_Non_Repeating_Character.cpp

Concepts: std::map, Character Frequency, Iteration, String Processing.

Problem Statement
Find the first non-repeating character in a given string using std::map.

Requirements
1. Accept a string as input.
2. Count the frequency of each character.
3. Identify the first character whose frequency is exactly one.
4. Display the character and its position.
5. If no non-repeating character exists, display an appropriate message.
6. Test the program with strings containing repeated and unique characters.
*/


#include <iostream>
#include <map>
#include <string>

int main() {

    // 1. Accept a string from the user
    std::string input;

    std::cout << "Enter a string: ";
    std::getline(std::cin, input);

    // 2. Create a map to store character frequencies
    std::map<char, int> frequency;

    // 3. Count the frequency of each character
    for (char ch : input) {
        frequency[ch]++;
    }

    // 4. Find the first non-repeating character
    bool found = false;

    for (std::string::size_type i = 0; i < input.length(); i++) {
        char ch = input[i];

        if (frequency[ch] == 1) {

            std::cout << "\nFirst Non-Repeating Character: " << ch << '\n';

            std::cout << "Position (0-based index): " << i << '\n';

            std::cout << "Position (1-based): " << i + 1 << '\n';

            found = true;
            break;
        }
    }

    // 5. Handle the case where no non-repeating character exists
    if (!found) {
        std::cout << "\nNo non-repeating character found.\n";
    }

    return 0;
}

/*
TEST CASES:

Test Case 1:
Input: swiss

Output:
First Non-Repeating Character: w
Position (0-based index): 1
Position (1-based): 2


Test Case 2:
Input: programming

Output:
First Non-Repeating Character: p
Position (0-based index): 0
Position (1-based): 1


Test Case 3:
Input: aabbcc

Output:
No non-repeating character found.


Test Case 4:
Input: abcde

Output:
First Non-Repeating Character: a
Position (0-based index): 0
Position (1-based): 1
*/
