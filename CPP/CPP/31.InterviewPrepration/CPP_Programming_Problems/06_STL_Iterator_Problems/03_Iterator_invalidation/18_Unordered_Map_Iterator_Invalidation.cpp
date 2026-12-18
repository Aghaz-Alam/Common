/*
Problem 18: Unordered Container Iterator Invalidation
File: 18_Unordered_Map_Iterator_Invalidation.cpp

Concepts: std::unordered_map, Rehashing, Bucket Count, Iterator Invalidation.

Problem Statement

Demonstrate iterator invalidation caused by rehashing in an unordered map.

Requirements
1. Create an unordered_map.
2. Insert several key-value pairs.
3. Store an iterator to an existing element.
4. Display the current bucket count and load factor.
5. Perform insertions that cause rehashing.
6. Explain why iterators are invalidated by rehashing.
7. Demonstrate how reserve() can help avoid unexpected rehashing during a planned insertion sequence.
Important: Rehashing invalidates iterators, but does not invalidate references or pointers to elements.
*/