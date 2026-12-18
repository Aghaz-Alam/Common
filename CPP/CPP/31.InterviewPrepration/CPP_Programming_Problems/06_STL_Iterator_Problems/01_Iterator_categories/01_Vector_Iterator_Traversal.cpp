/*
Problem 1: Traverse a Vector Using Iterators
File: 01_Vector_Iterator_Traversal.cpp

Concepts: Iterators, begin(), end(), Dereferencing, Increment Operator.

Problem Statement
Create a program that traverses a vector using iterators.

Requirements
1. Create a vector containing at least five integers.
2. Initialize an iterator using begin().
3. Traverse the vector using an iterator and a loop.
4. Access elements using the dereference operator *.
5. Demonstrate pre-increment and post-increment.
6. Display all elements without using index-based access.
*/

#include <iostream>
#include <vector>
int main(){
    // Step 1: Create a vector containing five integers
    std::vector<int> numbers = {10, 20, 30, 40, 50};

    // Step 2: Initialize an iterator using begin()
    std::vector<int>::iterator it = numbers.begin();

    std::cout << "Vector Elements Using Iterators:\n";

    // Step 3: Traverse using an iterator and a loop
    while (it != numbers.end()){
        // Step 4: Access the element using dereferencing (*)
        std::cout << *it << " ";

        // Step 5: Demonstrate pre-increment and post-increment
        ++it;  // Pre-increment: increment first, then use

        // it++; // Post-increment: use first, then increment
    }
    std::cout << "\n\nDemonstrating Pre-Increment:\n";
    it = numbers.begin();
    std::cout << "Current Element: " << *it << '\n';

    ++it;
    std::cout << "After Pre-Increment: " << *it << '\n';
    
    std::cout << "\nDemonstrating Post-Increment:\n";
    it = numbers.begin();
    std::cout << "Current Element: " << *it << '\n';

    it++;
    std::cout << "After Post-Increment: " << *it << '\n';

   return 0;
}
/*
Expected Output
Vector Elements Using Iterators:
10 20 30 40 50

Demonstrating Pre-Increment:
Current Element: 10
After Pre-Increment: 20

Demonstrating Post-Increment:
Current Element: 10
After Post-Increment: 20

Important concepts
Concept	            Explanation
begin()	            Returns an iterator pointing to the first element.
end()	            Returns an iterator pointing just after the last element.
*it	                Dereferences the iterator to access its current element.
++it	            Pre-increment: moves the iterator to the next element.
it++	            Post-increment: moves the iterator to the next element after producing its previous value.
it != numbers.end()	Checks whether the iterator has reached the end.

Important iterator concepts
Concept	                    Explanation
vector<int>::iterator	    Declares an iterator for a vector of integers.
begin()	                    Returns an iterator pointing to the first element.
end()	                    Returns an iterator pointing just after the last element.
*it	                        Dereferences the iterator to access its current element.
++it	                    Moves the iterator to the next element.
it++	                    Produces the old iterator value and then moves to the next element.
it != numbers.end()	        Checks whether the iterator has reached the end position.

Important interview point:
Both ++it and it++ move the iterator to the next element.
- ++it increments the iterator and returns the updated iterator.
- it++ returns the previous iterator value and then increments it.

For iterators, prefer ++it because it can avoid creating a temporary copy, 
particularly for non-trivial iterator types.

Remember: end() does not point to the last element. 
It points to the position immediately after the last element. 
Never dereference end().

-------------------------------
Q1. Does end() point to the last element?
No. It points to the position immediately after the last element.


Q2. Can we access an element using *numbers.end()?
No. Dereferencing end() results in undefined behavior.


Q3. Why do we prefer ++it over it++?
++it can be more efficient because it does not need to preserve the previous iterator value. 
This is particularly relevant for non-trivial iterator types.


Q4. Can we use it < numbers.end() instead of it != numbers.end()?
For a vector iterator, yes, because vector iterators support random access. 
However, != is more general and works with iterator categories that do not support relational 
comparisons.


Q5. Why are iterators useful?
Iterators provide a common way to traverse elements in STL containers such as vector, list, set, 
and map, without depending on index-based access.
*/