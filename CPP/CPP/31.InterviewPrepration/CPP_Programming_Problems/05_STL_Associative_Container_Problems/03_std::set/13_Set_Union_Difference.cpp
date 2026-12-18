/*
Problem 13: Find Union and Difference of Two Sets
File: 13_Set_Union_Difference.cpp

Concepts: std::set, Set Union, Set Difference, STL Algorithms.

Problem Statement
Perform union and difference operations on two sets.

Requirements
1. Create two sets containing integer elements.
2. Find the union of both sets.
3. Find the elements present only in the first set.
4. Find the elements present only in the second set.
5. Display all results in sorted order.
6. Use std::set_union() and std::set_difference().
*/

#include <iostream>
#include <set>
#include <algorithm>
#include <iterator>

int main()
{
    // Step 1: Create two sets
    std::set<int> firstSet = {10, 20, 30, 40, 50};
    std::set<int> secondSet = {30, 40, 50, 60, 70};

    // Step 2: Create sets to store results
    std::set<int> unionSet;
    std::set<int> firstDifference;
    std::set<int> secondDifference;

    // Step 3: Find union of both sets
    std::set_union(
        firstSet.begin(), firstSet.end(),
        secondSet.begin(), secondSet.end(),
        std::inserter(unionSet, unionSet.begin())
    );

    // Step 4: Find elements present only in the first set
    std::set_difference(
        firstSet.begin(), firstSet.end(),
        secondSet.begin(), secondSet.end(),
        std::inserter(firstDifference, firstDifference.begin())
    );

    // Step 5: Find elements present only in the second set
    std::set_difference(
        secondSet.begin(), secondSet.end(),
        firstSet.begin(), firstSet.end(),
        std::inserter(secondDifference, secondDifference.begin())
    );

    // Step 6: Display first set
    std::cout << "First Set: ";

    for (const auto& element : firstSet)
    {
        std::cout << element << " ";
    }

    // Display second set
    std::cout << "\nSecond Set: ";

    for (const auto& element : secondSet)
    {
        std::cout << element << " ";
    }

    // Step 7: Display union
    std::cout << "\n\nUnion: ";

    for (const auto& element : unionSet)
    {
        std::cout << element << " ";
    }

    // Step 8: Display first difference
    std::cout << "\nFirst Set Difference (A - B): ";

    for (const auto& element : firstDifference)
    {
        std::cout << element << " ";
    }

    // Step 9: Display second difference
    std::cout << "\nSecond Set Difference (B - A): ";

    for (const auto& element : secondDifference)
    {
        std::cout << element << " ";
    }

    return 0;
}
/*
Expected Output
First Set: 10 20 30 40 50
Second Set: 30 40 50 60 70

Union: 10 20 30 40 50 60 70
First Set Difference (A - B): 10 20
Second Set Difference (B - A): 60 70

--------------------------------------

Q1. What is set union?
It combines all unique elements from two sets.

Q2. What is set difference?
It finds elements present in one set but absent from another.

Q3. What is the difference between A - B and B - A?
- A - B: Elements present only in A.
- B - A: Elements present only in B.

Q4. Why do we use std::set_union() instead of manually inserting elements?
It performs the union operation directly on two sorted ranges and avoids writing 
the comparison logic ourselves.

Q5. Why must input ranges be sorted?
These algorithms compare elements in order and rely on sorted ranges to produce correct results.

Q6. What is std::inserter()?
It creates an insert iterator that allows STL algorithms to insert elements into containers 
such as std::set.

Q7. Can we use std::back_inserter() with a set?
No. std::back_inserter() requires a container that supports push_back(). 
A set uses insert(), so we use std::inserter().

Q8. What is the difference between std::set_union() and std::set_intersection()?
- Union returns all unique elements from both sets.
- Intersection returns only elements common to both sets.
*/