/*
Problem 2: Word Frequency Counter
File: 02_Map_Word_Frequency.cpp

Concepts: std::map, operator[], Key Lookup, Frequency Counting.

Problem Statement
Create a word frequency counter using std::map.

Requirements
1. Store a sentence containing multiple words.
2. Extract individual words from the sentence.
3. Store each word as a key and its frequency as the value.
4. Count how many times each word appears.
5. Display words in alphabetical order.
6. Display the word with the highest frequency.
7. Display all words whose frequency is greater than one.
*/


/*
Problem 2: Word Frequency Counter
File: 02_Map_Word_Frequency.cpp

Concepts:
std::map, operator[], Key Lookup, Frequency Counting
*/

#include <iostream>
#include <map>
#include <sstream>
#include <string>

int main() {
    // 1. Store a sentence
    std::string sentence =
        "C++ is powerful and C++ is popular because C++ is flexible";

    // 2. Create a map to store words and their frequencies
    std::map<std::string, int> wordFrequency;

    // 3. Extract individual words
    std::stringstream ss(sentence);
    std::string word;

    while (ss >> word) {
        // 4. Count word frequency
        wordFrequency[word]++;
    }

    // 5. Display words in alphabetical order
    std::cout << "Word Frequencies:\n";

    for (const auto& entry : wordFrequency) {
        std::cout << entry.first << " : "
                  << entry.second << '\n';
    }

    // 6. Find the word with the highest frequency
    std::string highestWord;
    int highestFrequency = 0;

    for (const auto& entry : wordFrequency) {
        if (entry.second > highestFrequency) {
            highestFrequency = entry.second;
            highestWord = entry.first;
        }
    }

    std::cout << "\nWord with Highest Frequency:\n";
    std::cout << highestWord << " : "
              << highestFrequency << '\n';

    // 7. Display words whose frequency is greater than one
    std::cout << "\nWords Repeated More Than Once:\n";

    for (const auto& entry : wordFrequency) {
        if (entry.second > 1) {
            std::cout << entry.first << " : "
                      << entry.second << '\n';
        }
    }

    return 0;
}
/*
Word Frequencies:
C++ : 3
and : 1
because : 1
flexible : 1
is : 3
popular : 1
powerful : 1

Word with Highest Frequency:
C++ : 3

Words Repeated More Than Once:
C++ : 3
is : 3
*/