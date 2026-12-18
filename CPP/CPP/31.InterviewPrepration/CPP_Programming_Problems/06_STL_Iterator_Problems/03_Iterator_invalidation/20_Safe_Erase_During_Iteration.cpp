/*
Problem 20: Iterator Invalidation — Safe Erasing During Traversal
File: 20_Safe_Erase_During_Iteration.cpp

Concepts: Iterator Invalidation, Erase Return Value, Iterator Traversal.

Problem Statement

Remove all even numbers from a vector while iterating through it.

Requirements
1. Create a vector containing both even and odd numbers.
2. Traverse the vector using an iterator.
3. Check whether the current element is even.
4. Remove even elements safely.
5. Use the iterator returned by erase().
6. Avoid incrementing an invalidated iterator.
7. Display the remaining elements.
*/