//Problem 2: Find Duplicate Elements Using unordered_map
/*
Concepts: unordered_map, Hashing, Frequency Counting, STL.

Problem Statement
Given a vector of integers, identify and print all elements that appear more than once.

Input
std::vector<int> v ={10, 20, 10, 30, 20, 40, 50, 30};

Requirements
1. Use `std::unordered_map`.
2. Count the frequency of each element.
3. Identify elements whose frequency is greater than one.
4. Print the duplicate elements along with their frequencies.
5. Do not use nested loops.

Question 2. Given a vector of integers, find all duplicate elements as above
using std::unordered_map.
*/

#include <iostream>
#include <vector>
#include <unordered_map>

int main(){
    std::vector<int> v = { 10, 20, 10, 30, 20, 40, 50, 30};

    std::unordered_map<int, int> frequency;

    // Count the frequency of elements
    for (const auto& elem : v) {
        frequency[elem]++;
    }   
    // Print duplicate elements and their frequencies
    std::cout << "Duplicate Elements:\n";
    for (const auto& pair : frequency) {
        if (pair.second > 1) {
            std::cout << pair.first << " -> " << pair.second << " times\n";
        }
    }

    return 0;
}
/*
Expected Output
Duplicate Elements:
10 -> 2 times
20 -> 2 times
30 -> 2 times


The order of output is not guaranteed because unordered_map does not maintain sorted order.

Interview Discussion

- What is `unordered_map`?
Ans: `unordered_map` is a hash table-based associative container in C++ that stores key-value pairs. It allows for fast retrieval of values based on keys, with average time complexity of O(1) for insertions and lookups.
- How does hashing work?
Ans: Hashing works by applying a hash function to a key to compute an index in an array (the hash table). This index determines where the key-value pair is stored. If two keys hash to the same index (a collision), the unordered_map handles it using techniques like chaining or open addressing.
- What is the average time complexity of insertion and lookup?
Ans: The average time complexity of insertion and lookup in an `unordered_map` is O(1), meaning that these operations can be performed in constant time on average. However, in the worst case (e.g., many collisions), the time complexity can degrade to O(n).
- What is a hash collision?
Ans: A hash collision occurs when two different keys produce the same hash value and therefore map to the same index in the hash table. This can lead to multiple key-value pairs being stored at the same index, which must be resolved using collision resolution techniques.
- Difference between `map` and `unordered_map`?
Ans: The main difference between `map` and `unordered_map` is that `map` is implemented as a balanced binary search tree (usually a Red-Black Tree) and maintains the keys in sorted order, while `unordered_map` is implemented as a hash table and does not maintain any order of the keys. As a result, `map` has O(log n) time complexity for insertions and lookups, while `unordered_map` has average O(1) time complexity for these operations.
*/