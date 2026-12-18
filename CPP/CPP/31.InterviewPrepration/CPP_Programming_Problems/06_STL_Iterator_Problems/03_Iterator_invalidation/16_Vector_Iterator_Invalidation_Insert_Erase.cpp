/*
Problem 16: Vector Iterator Invalidation — Insert and Erase
File: 16_Vector_Iterator_Invalidation_Insert_Erase.cpp

Concepts: Iterator Invalidation, insert(), erase(), Element Shifting.

Problem Statement

Demonstrate how insertion and erasure affect vector iterators.

Requirements
1. Create a vector containing integer values.
2. Store iterators pointing to different positions.
3. Insert an element in the middle.
4. Explain which iterators are invalidated.
5. Erase an element from the middle.
6. Explain how iterators at and after the erased position become invalid.
7. Use the iterator returned by erase() to continue traversal safely.
*/