/*
Problem 14: Find the Kth Smallest Element
File: 14_Set_Kth_Smallest_Element.cpp

Concepts: std::set, Sorted Storage, Iterators, advance().

Problem Statement
Find the Kth smallest unique element from an integer array using std::set.

Requirements
1. Create a vector containing duplicate integers.
2. Insert all elements into a set.
3. Accept a value of K.
4. Find the Kth smallest element.
5. Handle invalid values of K.
6. Display the result.
*/

#include <iostream>
#include <vector>
#include <set>
#include <iterator>

int main()
{
    // Step 1: Create a vector containing duplicate integers
    std::vector<int> numbers = {
        50, 20, 40, 10, 30, 20, 60, 40, 70
    };

    // Step 2: Insert all elements into a set
    std::set<int> uniqueNumbers;

    for (int i = 0; i < static_cast<int>(numbers.size()); i++)
    {
        uniqueNumbers.insert(numbers[i]);
    }

    // Step 3: Accept K from the user
    int k;

    std::cout << "Enter the value of K: ";
    std::cin >> k;

    // Step 4: Validate K
    if (k <= 0 || k > static_cast<int>(uniqueNumbers.size()))
    {
        std::cout << "Invalid K. Please enter a value between 1 and " << uniqueNumbers.size() << ".\n";
    }
    else
    {
        // Step 5: Find the Kth smallest element
        auto it = uniqueNumbers.begin();

        std::advance(it, k - 1);

        // Step 6: Display the result
        std::cout << "Kth Smallest Element: " << *it << "\n";
    }

    return 0;
}
/*
Sample Input and Output

Input:
Enter the value of K: 3

Output:
Kth Smallest Element: 30


-------------------------------

Q1. Why do we use std::set for finding the Kth smallest unique element?
Because a set automatically removes duplicates and stores elements in ascending order.

Q2. What does begin() return?
It returns an iterator pointing to the first element in the set.

Q3. What is std::advance()?
It moves an iterator by a specified number of positions.

Q4. Why do we use k - 1?
Because the iterator initially points to the first element, 
which represents the first smallest element.

Q5. What does *it mean?
It dereferences the iterator and accesses the element at its current position.

Q6. Is std::advance() an O(1) operation?
Not always. Its complexity depends on the iterator category. 
For a std::set bidirectional iterator, advancing by K positions takes O(K) time.

Q7. Can we use std::advance() with a vector iterator?
Yes. A vector supports random-access iterators, so advancing by K positions takes O(1) time.

Q8. What happens if K is greater than the number of unique elements?
The program rejects K before advancing the iterator, preventing an invalid iterator position.

Key takeaway: A std::set gives us sorted unique elements. 
Start from begin(), move K - 1 positions using std::advance(), 
and dereference the iterator to obtain the Kth smallest element.
*/