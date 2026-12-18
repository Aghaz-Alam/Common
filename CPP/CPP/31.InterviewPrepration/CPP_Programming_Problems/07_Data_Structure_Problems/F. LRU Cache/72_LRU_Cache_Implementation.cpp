/*
Problem 72: LRU Cache Implementation Using List and Unordered Map
File: 72_LRU_Cache_Implementation.cpp

Concepts: LRU Cache, Doubly Linked List, unordered_map, Hashing, O(1) Operations.

Problem Statement

Implement an LRU cache with a fixed capacity using std::list and std::unordered_map.

Requirements
1. Create an LRUCache class.
2. Accept cache capacity through the constructor.
3. Use a doubly linked list to maintain usage order.
4. Use an unordered map to locate cached keys.
5. Implement get(key) to retrieve a value.
6. Move a recently accessed element to the front.
7. Implement put(key, value) to insert or update a value.
8. When capacity is exceeded, remove the least recently used element from the back.
9. Ensure average O(1) time complexity for get() and put().
10. Display the cache contents after each operation.
*/