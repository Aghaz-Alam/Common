/*
Problem 26: Find the Kth Largest Element
File: 26_Multiset_Kth_Largest_Element.cpp

Concepts: std::multiset, Reverse Iterators, Duplicate Elements, Iteration.

Problem Statement
Find the Kth largest element in an integer array using std::multiset.

Requirements
1. Create a vector containing duplicate values.
2. Insert all values into a multiset.
3. Accept the value of K.
4. Find the Kth largest element using reverse iterators.
5. Preserve duplicate occurrences when determining K.
6. Handle invalid K values.
*/

#include <iostream>
#include <vector>
#include <set>

int main()
{
    // Step 1: Create a vector containing duplicate values
    std::vector<int> numbers = { 50, 20, 40, 10, 30, 20, 60, 40, 70, 50};

    // Step 2: Insert all vector elements into a multiset
    std::multiset<int> numberSet;
    for (std::size_t i = 0; i < numbers.size(); ++i)
    {
        numberSet.insert(numbers[i]);
    }

    // Step 3: Display elements in ascending order
    std::cout << "Elements in ascending order:\n";
    for (auto it = numberSet.begin();it != numberSet.end(); ++it)
    {
        std::cout << *it << " ";
    }
    std::cout << '\n';

    // Step 4: Accept K from the user
    int k;
    std::cout << "\nEnter the value of K: ";
    std::cin >> k;

    // Step 5: Validate K
    if (k <= 0 || static_cast<std::size_t>(k) > numberSet.size())
    {
        std::cout << "Invalid K value.\n";
        return 0;
    }

    // Step 6: Find Kth largest element using reverse iterator
    auto it = numberSet.rbegin();
    for (int i = 1; i < k; ++i)
    {
        ++it;
    }

    // Step 7: Display the result
    std::cout << k << "th largest element: " << *it << '\n';

    return 0;
}
/*
Expected Output
Example 1: K = 3
Elements in ascending order:
10 20 20 30 40 40 50 50 60 70

Enter the value of K: 3
3th largest element: 50


Example 2: K = 5
Elements in ascending order:
10 20 20 30 40 40 50 50 60 70

Enter the value of K: 5
5th largest element: 40


Example 3: Invalid K
Elements in ascending order:
10 20 20 30 40 40 50 50 60 70

Enter the value of K: 15
Invalid K value.
*/