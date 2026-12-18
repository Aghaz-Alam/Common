/*
Problem 36: Custom Hashing — Pair of Integers
File: 36_Unordered_Set_Custom_Pair_Hash.cpp

Concepts: Custom Hashing, std::pair, Hash Combination, Equality.

Problem Statement
Create an unordered set that stores unique pairs of integers.

Requirements
1. Create a collection of integer pairs.
2. Implement a custom hash function for std::pair<int, int>.
3. Implement an equality function for pair comparison.
4. Insert multiple pairs.
5. Prevent duplicate pairs.
6. Search for a specific pair.
7. Display all unique pairs.
*/

#include <iostream>
#include <utility>
#include <unordered_set>

using namespace std;

// Custom hash function for pair<int, int>
struct PairHash
{
    size_t operator()(const pair<int, int>& p) const
    {
        size_t hash1 = hash<int>()(p.first);
        size_t hash2 = hash<int>()(p.second);

        // Combine both hash values
        return hash1 ^ (hash2 << 1);
    }
};

// Custom equality function for pair<int, int>
struct PairEqual
{
    bool operator()(const pair<int, int>& p1,
                    const pair<int, int>& p2) const
    {
        return p1.first == p2.first &&
               p1.second == p2.second;
    }
};

int main()
{
    // Unordered set storing unique integer pairs
    unordered_set<pair<int, int>, PairHash, PairEqual> pairs;

    // Insert multiple pairs
    pairs.insert({10, 20});
    pairs.insert({30, 40});
    pairs.insert({50, 60});
    pairs.insert({70, 80});
    pairs.insert({10, 30});
    pairs.insert({20, 40});

    cout << "PAIR INSERTION\n";
    cout << "--------------\n";

    // Attempt to insert duplicate pairs
    auto result1 = pairs.insert({10, 20});
    auto result2 = pairs.insert({30, 40});

    cout << "Pair (10, 20): "
         << (result1.second ? "Inserted" : "Duplicate rejected")
         << endl;

    cout << "Pair (30, 40): "
         << (result2.second ? "Inserted" : "Duplicate rejected")
         << endl;

    // Search for a specific pair
    pair<int, int> searchPair = {50, 60};

    auto it = pairs.find(searchPair);

    cout << "\nPAIR SEARCH\n";
    cout << "-----------\n";

    if (it != pairs.end())
    {
        cout << "Pair found: ("
             << it->first << ", " << it->second << ")"
             << endl;
    }
    else
    {
        cout << "Pair not found.\n";
    }

    // Search for a pair that does not exist
    pair<int, int> missingPair = {90, 100};

    auto it2 = pairs.find(missingPair);

    if (it2 == pairs.end())
    {
        cout << "Pair (90, 100) not found.\n";
    }

    // Display all unique pairs
    cout << "\nALL UNIQUE PAIRS\n";
    cout << "----------------\n";

    for (const auto& p : pairs)
    {
        cout << "(" << p.first << ", " << p.second << ")"
             << endl;
    }

    cout << "\nTotal unique pairs: " << pairs.size() << endl;

    return 0;
}
/*
Expected Output
The iteration order of unordered_set is unspecified. One possible output is:
PAIR INSERTION
--------------
Pair (10, 20): Duplicate rejected
Pair (30, 40): Duplicate rejected

PAIR SEARCH
-----------
Pair found: (50, 60)
Pair (90, 100) not found.

ALL UNIQUE PAIRS
----------------
(20, 40)
(10, 30)
(70, 80)
(50, 60)
(30, 40)
(10, 20)

Total unique pairs: 6

----------------------------------
Understand the Concepts
A. What is std::pair?
std::pair is a standard library class template that stores two values together.

Declaration:
pair<int, int> p;

Here:
- first stores the first integer.
- second stores the second integer.

Initialization:
pair<int, int> p1 = {10, 20};

Accessing the values:
cout << p1.first;   // 10
cout << p1.second;  // 20

You can also create a pair using make_pair():
pair<int, int> p2 = make_pair(30, 40);

In this problem, each pair represents two related integer values.

For example:
(10, 20)
(30, 40)
(50, 60)

----------------------------------
B. Why do we need custom hashing for pairs?
Consider this declaration:
unordered_set<pair<int, int>> pairs;

In C++14, the standard library does not provide a portable std::hash specialization 
for std::pair<int, int>.

Therefore, we implement our own hash function.
unordered_set<pair<int, int>, PairHash, PairEqual> pairs;

We provide:
- PairHash: Calculates the hash value.
- PairEqual: Compares two pairs.

----------------------------------
C. Understanding the custom hash function
struct PairHash
{
    size_t operator()(const pair<int, int>& p) const
    {
        size_t hash1 = hash<int>()(p.first);
        size_t hash2 = hash<int>()(p.second);

        return hash1 ^ (hash2 << 1);
    }
};


Let's break this down.
1. Hash the first integer
size_t hash1 = hash<int>()(p.first);

For the pair:
pair<int, int> p = {10, 20};

The expression:
p.first

returns 10.
We calculate the hash value of 10.

----------------------------------
2. Hash the second integer
size_t hash2 = hash<int>()(p.second);

The expression:
p.second

returns 20.
We calculate the hash value of 20.

Now we have two hash values:
hash1 = hash(10)
hash2 = hash(20)

----------------------------------
3. Combine both hash values
return hash1 ^ (hash2 << 1);

This is called hash combination.
It combines the two individual hash values into one hash value.

Let's understand the operators.
Operator	    Meaning
^	            Bitwise XOR
<<	            Left shift

hash2 << 1 shifts the bits of hash2 one position to the left.
Then XOR combines the shifted second hash with the first hash.

Conceptually:
Hash combination
Pair: (10, 20)
        --------------------------------------------------------
        |   First value             |             Second value |
        |    hash(10)               |               hash(20)   |
        |     hash1                 |                hash2     |
        --------------------------------------------------------
                                    |
                                    V
                           hash1 ^ (hash2 << 1)
                                    |
                                    V
Combined hash value

Important: 
This is a simple hash-combination technique for learning. 
Hash collisions are still possible. 
Different pairs can produce the same hash value, and that is acceptable as long as the 
equality function correctly distinguishes them.

--------------------------------
D. Understanding the custom equality function
struct PairEqual
{
    bool operator()(const pair<int, int>& p1, const pair<int, int>& p2) const
    {
        return p1.first == p2.first && p1.second == p2.second;
    }
};

This function checks whether both elements of two pairs are equal.

Example:
pair<int, int> p1 = {10, 20};
pair<int, int> p2 = {10, 20};

Comparison:
p1.first == p2.first &&
p1.second == p2.second

Result:
10 == 10  -> true
20 == 20  -> true

true && true -> true

Therefore, the pairs are equal.

Now consider:
pair<int, int> p3 = {20, 10};

Comparison:
(10, 20) != (20, 10)

These pairs are different because the order of their elements matters.

Remember: (10, 20) and (20, 10) are different pairs.


--------------------------------
E. Understanding the unordered_set declaration
unordered_set<pair<int, int>, PairHash, PairEqual> pairs;

There are three template parameters:
Parameter	    Meaning
pair<int, int>	Element type
PairHash	    Custom hash function
PairEqual	    Custom equality function

The set stores unique pairs.

--------------------------------
F. How duplicate pairs are rejected
pairs.insert({10, 20});

Suppose we insert the same pair again:
auto result = pairs.insert({10, 20});

The container:
1. Calculates the hash of the new pair.
2. Identifies the appropriate bucket.
3. Uses the equality function to check for an equivalent pair.
4. Rejects the insertion if an equivalent pair already exists.
The return value:
result.second


- true: Pair successfully inserted.
- false: Pair already exists.

--------------------------------
G. How to search for a pair
pair<int, int> searchPair = {50, 60};

auto it = pairs.find(searchPair);

The find() function searches for the complete pair.
Internally, it uses the hash and equality functions.

Check the result:
if (it != pairs.end())

If found, access the pair using:
it->first
it->second

For example:
cout << it->first << ", " << it->second;

Output:
50, 60

--------------------------------
Important Test Cases
First pair	    Second pair	    Expected equality
(10,20)	        (10,20)	        Equal
(10,20)	        (20,10)	        Not equal
(10,20)	        (10,30)	        Not equal
(50,60)	        (50,60)	        Equal
(0,0)	        (0,0)	        Equal

--------------------------------
5. Time Complexity
Let n be the number of unique pairs.
Operation	        Average case	Worst case
Insert	            O(1)	        O(n)
Search (find)	    O(1)	        O(n)
Duplicate checking	O(1)	        O(n)
Display all pairs	O(n)	        O(n)

--------------------------------
Important Interview Questions
Q1. Why do we need a custom hash function for pair<int,int> in C++14?
Because C++14 does not provide a portable standard hash specialization for std::pair. 
We need to implement one before using pairs as elements in an unordered_set.


Q2. What is hash combination?
Hash combination means combining the hash values of multiple members into one hash value 
representing the complete object.


Q3. What is the purpose of XOR (^)?
XOR is a bitwise operator that combines corresponding bits of two values. 
It is one technique used in hash combination.


Q4. Are (10,20) and (20,10) equal?
No. A pair is ordered. The first and second elements have different positions.


Q5. Can two different pairs have the same hash value?
Yes. This is called a hash collision. The equality function distinguishes the pairs.


Q6. What happens if two equal pairs produce different hash values?
That violates the hash and equality requirements of unordered_set and can result in incorrect 
lookup behavior.


Q7. Does unordered_set maintain sorted order?
No. Its iteration order is unspecified.


Q8. Can we use std::set<pair<int,int>> instead?
Yes. std::set already supports lexicographical ordering of pairs. 
A custom hash function is not required, but the elements are stored in sorted order 
rather than using hashing.


Key takeaway: 
When storing a user-defined or compound type in an unordered_set, 
you need a hash function to calculate a hash value and an equality function to 
identify duplicates. 

For a pair, both first and second must be considered when checking equality.

*/