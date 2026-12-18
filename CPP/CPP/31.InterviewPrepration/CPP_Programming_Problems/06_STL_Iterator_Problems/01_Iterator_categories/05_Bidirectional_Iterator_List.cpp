/*
Problem 5: Bidirectional Iterator — List Traversal
File: 05_Bidirectional_Iterator_List.cpp

Concepts: Bidirectional Iterator, std::list, Increment, Decrement.

Problem Statement
Traverse a doubly linked list in both forward and backward directions.

Requirements
1. Create a std::list<int>.
2. Traverse the list from beginning to end.
3. Traverse the list from end to beginning using reverse iterators or bidirectional iterators.
4. Demonstrate ++ and -- operations.
5. Display the elements in both directions.
6. Explain why --begin() is invalid.
*/

#include <iostream>
#include <list>

int main() {

    // Step 1: Create a doubly linked list
    std::list<int> numbers = {10, 20, 30, 40, 50};

    // Step 2: Traverse from beginning to end
    std::cout << "Forward Traversal:\n";

    std::list<int>::iterator it;

    for (it = numbers.begin(); it != numbers.end(); ++it) {
        std::cout << *it << " ";
    }

    // Step 3: Traverse from end to beginning
    std::cout << "\n\nBackward Traversal:\n";

    std::list<int>::reverse_iterator rit;

    for (rit = numbers.rbegin(); rit != numbers.rend(); ++rit) {
        std::cout << *rit << " ";
    }

    // Step 4: Demonstrate increment operation
    std::cout << "\n\nDemonstrating Increment (++):\n";

    it = numbers.begin();

    std::cout << "Current Element: " << *it << '\n';

    ++it;

    std::cout << "After Increment: " << *it << '\n';

    // Step 5: Demonstrate decrement operation
    std::cout << "\nDemonstrating Decrement (--):\n";

    it = numbers.end();

    --it;

    std::cout << "After Decrement from end(): " << *it << '\n';

    --it;

    std::cout << "After Another Decrement: " << *it << '\n';

    // Demonstrate why --begin() is invalid
    // it = numbers.begin();
    // --it;  // Undefined behavior: do not decrement begin()

    return 0;
}
/*
Expected output
Forward Traversal:
10 20 30 40 50

Backward Traversal:
50 40 30 20 10

Demonstrating Increment (++):
Current Element: 10
After Increment: 20

Demonstrating Decrement (--):
After Decrement from end(): 50
After Another Decrement: 40


---------------------------------
What is a Bidirectional Iterator?
A bidirectional iterator is an iterator that allows us to traverse elements in both directions.

It supports:
- Reading elements using *.
- Moving forward using ++.
- Moving backward using --.
- Comparing iterators using == and !=.
Unlike a forward iterator, a bidirectional iterator can move in both directions.

Examples of containers supporting bidirectional iterators:
- std::list
- std::set
- std::multiset
- std::map
- std::multimap

---------------------------------
Understanding std::list
std::list is an STL container that implements a doubly linked list.

Each node contains:
1. Data (stored value).
2. Pointer to the next node.
3. Pointer to the previous node.

For example:
std::list<int> numbers = {10, 20, 30, 40, 50};

Conceptually:
NULL <- 10 <-> 20 <-> 30 <-> 40 <-> 50 -> NULL

Because each node maintains links to both the previous and next nodes, 
traversal is possible in both directions.

---------------------------------
Forward traversal
for (it = numbers.begin();it != numbers.end();++it){
    std::cout << *it << " ";
}

Here:
- begin() points to the first element.
- end() represents the position after the last element.
- *it accesses the current element.
- ++it moves to the next element.

Output:
10 20 30 40 50

---------------------------------
6. Backward traversal using reverse iterators
for (rit = numbers.rbegin(); rit != numbers.rend(); ++rit) {
    std::cout << *rit << " ";
}
This is an important concept.

What are reverse iterators?
Reverse iterators allow us to traverse a container in the opposite direction.
Function	        Meaning
rbegin()	        Returns a reverse iterator pointing to the last element.
rend()	            Returns a reverse iterator representing the position before the first element.
++rit	            Moves backward through the original container.
*rit	            Accesses the current element.

Output:
50 40 30 20 10
Important: Although we use ++rit, the reverse iterator moves backward through the original list.

---------------------------------
7. Understanding increment and decrement
Increment (++it)
it = numbers.begin();
std::cout << *it << '\n';  // 10

++it;
std::cout << *it << '\n';  // 20

The iterator moves from 10 to 20.

Decrement (--it)
it = numbers.end();

--it;
std::cout << *it << '\n';  // 50

Remember that end() does not point to the last element. 
It points immediately after the last element.

Therefore, decrementing end() moves the iterator to the last element.

---------------------------------
Why is --begin() invalid?
Consider:
NULL <- 10 <-> 20 <-> 30 <-> 40 <-> 50 -> NULL
        ^
      begin()

The iterator returned by begin() points to the first element.
There is no valid element before it.

Therefore:
it = numbers.begin();
--it;

This results in undefined behavior.
It is not a valid way to reach an element before the beginning.

Remember:
- ++end() is invalid.
- --begin() is invalid.
- --end() is valid for a non-empty list.

---------------------------------
Forward Iterator vs. Bidirectional Iterator
Feature	            Forward Iterator	Bidirectional Iterator
*it	                Supported	        Supported
++it	            Supported	        Supported
it++	            Supported	        Supported
--it	            Not supported	    Supported
it--	            Not supported	    Supported
Direction	        Forward	            Forward and backward
Example	            std::forward_list	std::list


-----------------------------------
Q1. What is a bidirectional iterator?
An iterator that supports both forward and backward traversal using increment and 
decrement operators.


Q2. Why does std::list support bidirectional iterators?
Because it is implemented as a doubly linked list, where each node maintains links to 
both the next and previous nodes.


Q3. What is the difference between begin() and rbegin()?
- begin() points to the first element.
- rbegin() points to the last element through a reverse iterator.


Q4. What is the difference between end() and rend()?
- end() represents the position after the last element.
- rend() represents the reverse-iterator position before the first element.


Q5. Can we use --it with a reverse iterator?
Yes, but it moves in the opposite direction to ++rit in terms of the original container. 
Specifically, --rit moves forward through the original list.


Q6. Does std::list support index-based access?
No. Unlike std::vector, std::list does not provide operator[]. 
We use iterators to access its elements.


11. Key takeaway
Iterator category	        Traversal capability	                Example
Input	                    Read forward, single pass	            istream_iterator
Output	                    Write forward	                        ostream_iterator
Forward	                    Read/write forward, multiple passes	    forward_list
Bidirectional	            Forward and backward	                list
Random Access	            Jump to any position	                vector, deque

Interview point: A bidirectional iterator supports both ++ and --, 
but it does not support direct random access such as it + 3. 
That capability belongs to random-access iterators.
*/