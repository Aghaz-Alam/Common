/*
Problem 17: List Iterator Invalidation
File: 17_List_Iterator_Invalidation.cpp

Concepts: Iterator Stability, std::list, insert(), erase().

Problem Statement

Demonstrate iterator validity during insertion and erasure in a list.

Requirements
1. Create a std::list<int>.
2. Store iterators pointing to different elements.
3. Insert elements before and after existing positions.
4. Demonstrate that insertion does not invalidate existing iterators.
5. Erase a particular element.
6. Demonstrate that only iterators referring to erased elements are invalidated.
7. Continue traversal using the returned iterator from erase().
*/