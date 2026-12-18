/*
Problem 9: Group Anagrams
File: 09_Unordered_Map_Group_Anagrams.cpp

Concepts: std::unordered_map, String Processing, Sorting, Grouping.

Problem Statement
Group words that contain the same characters using std::unordered_map.

Requirements
1. Create a vector containing multiple words.
2. Sort the characters of each word to create a common key.
3. Use the sorted word as the map key.
4. Store original words belonging to the same group.
5. Display all anagram groups.
6. Handle words that do not have matching anagrams.
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <algorithm>

int main(){
    // Step 1: Create a vector containing multiple words
    std::vector<std::string> words = {
        "listen",
        "silent",
        "enlist",
        "hello",
        "below",
        "elbow",
        "cat",
        "act",
        "dog"
    };

    // Step 2: Create an unordered_map
    // Sorted word -> Original words belonging to that group
    std::unordered_map<std::string, std::vector<std::string>> anagramGroups;

    // Step 3: Process each word
    for (int i = 0; i < static_cast<int>(words.size()); i++){
        std::string key = words[i];

        // Sort characters to create a common key
        std::sort(key.begin(), key.end());

        // Store the original word using the sorted word as key
        anagramGroups[key].push_back(words[i]);
    }

    // Step 4: Display all anagram groups
    std::cout << "Anagram Groups:\n";

    for (const auto& group : anagramGroups){
        std::cout << "Group: ";

        for (int i = 0; i < static_cast<int>(group.second.size()); i++){
            std::cout << group.second[i] << " ";
        }

        std::cout << "\n";
    }

    return 0;
}
/*
Expected Output
One possible output. 
The order of groups may vary because unordered_map does not maintain a fixed iteration order.

Anagram Groups:
Group: dog
Group: cat act
Group: hello
Group: below elbow
Group: listen silent enlist

------------------------------------------

Q1. What is an anagram?
An anagram is a word formed by rearranging all the characters of another word.
Example: listen and silent.

Q2. Why do we sort the characters of each word?
Sorting creates a common representation for words containing the same characters. 
For example, both listen and silent become eilnst.

Q3. Why use unordered_map?
It allows us to group words using a common key, with average constant-time lookup and insertion.

Q4. Why is the map value a vector?
Because multiple original words can have the same sorted key. 
A vector allows us to store all those words together.

Q5. What happens when we use anagramGroups[key] for a new key?
It creates a new map entry. 
Since the mapped type is a vector, it is default-constructed as an empty vector.

Q6. Does unordered_map maintain sorted order?
No. Its iteration order is unspecified. 
If sorted group order is required, std::map can be used instead.

Q7. What is the difference between an anagram key and the original word?
The anagram key is the sorted version used for grouping. 
The original word is preserved in the vector for displaying the actual input.
*/