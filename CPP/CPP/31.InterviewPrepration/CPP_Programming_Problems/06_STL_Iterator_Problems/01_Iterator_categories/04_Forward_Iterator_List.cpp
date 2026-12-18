/*
Problem 4: Forward Iterator — Linked List Traversal
File: 04_Forward_Iterator_List.cpp

Concepts: Forward Iterator, std::forward_list, Increment Operator, Single-Direction Traversal.

Problem Statement
Create a program that traverses a forward list using forward iterators.

Requirements
1. Create a std::forward_list<int>.
2. Traverse the elements using begin() and end().
3. Insert an element at the beginning.
4. Search for a particular element.
5. Demonstrate that forward iterators support increment but not decrement.
6. Explain why backward traversal is not supported.
*/

#include <iostream>
#include <forward_list>
#include <algorithm>

int main() {
    // Step 1: Create a forward_list
    std::forward_list<int> numbers = {10, 20, 30, 40, 50};

    // Step 2: Traverse using a forward iterator
    std::cout << "Forward List Elements:\n";
    std::forward_list<int>::iterator it;
    for (it = numbers.begin(); it != numbers.end(); ++it) {
        std::cout << *it << " ";
    }

    // Step 3: Insert an element at the beginning
    numbers.push_front(5);
    std::cout << "\n\nAfter Inserting 5 at the Beginning:\n";
    for (it = numbers.begin(); it != numbers.end(); ++it) {
        std::cout << *it << " ";
    }

    // Step 4: Search for a particular element
    int searchValue = 30;
    it = std::find(numbers.begin(), numbers.end(), searchValue);
    std::cout << "\n\nSearching for: " << searchValue << '\n';
    if (it != numbers.end()) {
        std::cout << "Element " << searchValue << " found in the forward list.\n";
    } else {
        std::cout << "Element " << searchValue << " not found in the forward list.\n";
    }

    // Step 5: Demonstrate forward iterator increment
    it = numbers.begin();
    std::cout << "\nDemonstrating Forward Iterator:\n";
    std::cout << "Current Element: " << *it << '\n';

    ++it;
    std::cout << "After Increment: " << *it << '\n';

    // Decrement is not supported by forward iterators.
    // --it;  // Compilation error

    return 0;
}
/*
Expected output
Forward List Elements:
10 20 30 40 50

After Inserting 5 at the Beginning:
5 10 20 30 40 50

Searching for: 30
Element 30 found in the forward list.

Demonstrating Forward Iterator:
Current Element: 5
After Increment: 10

-----------------------------
What is a Forward Iterator?
A forward iterator is an iterator that allows us to move through elements in one direction: 
forward.

It supports:
- Reading elements using *.
- Writing elements when the underlying iterator permits it.
- Moving to the next element using ++.
- Comparing iterators using == and !=.
- Traversing the container multiple times using separate iterator passes.
It does not support moving backwards using --.

-----------------------------
Understanding std::forward_list
std::forward_list is an STL container that implements a singly linked list.

Each node contains:
1. Data (the stored value).
2. A pointer to the next node.

For example:
std::forward_list<int> numbers = {10, 20, 30, 40, 50};

Conceptually, its structure is:
HEAD
 |
 v
10 -> 20 -> 30 -> 40 -> 50 -> NULL

Each node knows where the next node is, but it does not store a link to the previous node.

-----------------------------
Understanding insertion at the beginning
numbers.push_front(5);

push_front() inserts a new element at the beginning of the forward list.

Before insertion:
10 -> 20 -> 30 -> 40 -> 50

After insertion:
5 -> 10 -> 20 -> 30 -> 40 -> 50

Important: 
std::forward_list does not provide push_back() because it is designed as a 
singly linked list with forward-only traversal.

-----------------------------
Understanding forward iterator traversal
for (it = numbers.begin(); it != numbers.end();++it) {
    std::cout << *it << " ";
}

Let's understand the execution:
Operation	                Explanation
numbers.begin()	            Returns an iterator pointing to the first element.
numbers.end()	            Returns an iterator representing the position after the last element.
*it	                        Accesses the current element.
++it	                    Moves to the next element.
it != numbers.end()	        Checks whether traversal has reached the end.

7. Understanding element searching
it = std::find(numbers.begin(),numbers.end(),searchValue);

std::find() searches for a particular value within the specified range.
If the element is found, it returns an iterator pointing to that element.
If it is not found, it returns numbers.end().

For example:
int searchValue = 30;

The iterator points to the node containing 30.

-----------------------------
Why is backward traversal not supported?
Consider: 10 -> 20 -> 30 -> 40 -> 50

Suppose the iterator currently points to 30.

Using:
++it;

It can move to 40 because the current node stores a link to the next node.

But using:
--it;

It cannot move to 20 because the current node does not store a link to the previous node.

Therefore:
--it;  // Compilation error

Forward iterators support increment but not decrement.

-----------------------------
Forward Iterator vs. Bidirectional Iterator
Feature	            Forward Iterator	        Bidirectional Iterator
*it	                Supported	                Supported
++it	            Supported	                Supported
it++	            Supported	                Supported
--it	            Not supported	            Supported
it--	            Not supported	            Supported
Direction	        Forward only	            Forward and backward
Example container	std::forward_list	        std::list


-----------------------------
Q1. What is a forward iterator?
An iterator that supports reading and moving through elements in the forward direction.


Q2. Why does std::forward_list use forward iterators?
Because it implements a singly linked list in which each node stores a link to the next node, 
not the previous node.


Q3. What is the difference between std::list and std::forward_list?
- std::list is a doubly linked list.
- std::forward_list is a singly linked list.


Q4. Can we use std::find() with a forward iterator?
Yes. std::find() requires an input iterator, and a forward iterator provides the required 
input-iterator operations.


Q5. What is the time complexity of searching in a forward list?
O(n), because elements may need to be checked one by one.


Q6. What is the time complexity of push_front()?
O(1), because a new node can be inserted at the beginning without traversing the entire list.
11. Key takeaway
Remember the iterator categories:
- Input Iterator — Read elements.
- Output Iterator — Write elements.
- Forward Iterator — Read/write and move forward.
- Bidirectional Iterator — Move forward and backward.
- Random Access Iterator — Jump to any position.

Important interview point: 
A forward iterator supports multiple passes, unlike a single-pass input iterator. 
However, it does not support backward traversal or random access.
*/