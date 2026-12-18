/*
LRU stands for Least Recently Used.
An LRU cache stores a limited number of key-value pairs. 
When the cache reaches its capacity and a new item must be inserted, 
it removes the item that has not been accessed for the longest time.


The standard implementation uses:
- std::list — maintains the order of recently used elements.
- std::unordered_map — provides fast key lookup.


*/