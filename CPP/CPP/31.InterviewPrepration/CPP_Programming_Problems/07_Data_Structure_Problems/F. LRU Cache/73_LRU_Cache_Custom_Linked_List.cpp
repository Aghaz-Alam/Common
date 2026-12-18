/*
Problem 73: LRU Cache Using Custom Doubly Linked List
File: 73_LRU_Cache_Custom_Linked_List.cpp

Concepts: Custom Doubly Linked List, Hash Map, Pointer Manipulation, Cache Eviction.

Problem Statement

Implement an LRU cache without using std::list.

Requirements
1. Create a custom doubly linked list node containing key, value, previous, and next pointers.
2. Create dummy head and tail nodes.
3. Implement addToFront().
4. Implement removeNode().
5. Implement moveToFront().
6. Implement removeLeastRecentlyUsed().
7. Use unordered_map to map keys to node pointers.
8. Implement get() and put().
9. Handle cache capacity correctly.
10. Release all dynamically allocated nodes.
*/