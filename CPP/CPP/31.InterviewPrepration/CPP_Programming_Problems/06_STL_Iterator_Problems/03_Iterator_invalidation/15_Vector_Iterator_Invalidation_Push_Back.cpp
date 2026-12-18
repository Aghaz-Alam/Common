/*
Problem 15: Vector Iterator Invalidation — Push Back
File: 15_Vector_Iterator_Invalidation_Push_Back.cpp

Concepts: Iterator Invalidation, Vector Reallocation, Capacity, Undefined Behavior.

Problem Statement
Demonstrate iterator invalidation when inserting elements into a vector.

Requirements
1. Create a vector containing integer values.
2. Store an iterator pointing to one of its elements.
3. Display the vector size and capacity.
4. Insert additional elements using push_back().
5. Demonstrate a case where reallocation invalidates existing iterators.
6. Explain why using the old iterator after reallocation is unsafe.
7. Repeat the experiment using reserve() and compare the behavior.
Important: Do not dereference an invalidated iterator. 
Demonstrate invalidation through capacity and safe, controlled experiments rather than intentionally executing undefined behavior.
*/