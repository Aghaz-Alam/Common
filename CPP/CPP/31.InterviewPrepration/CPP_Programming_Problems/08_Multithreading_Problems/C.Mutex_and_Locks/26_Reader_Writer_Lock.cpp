/*
Problem 26: Reader-Writer Lock Using Shared Mutex
File: 26_Reader_Writer_Lock.cpp

Concepts: Readers-Writers Problem, shared_mutex, shared_lock, Exclusive Locking.

Problem Statement

Implement a thread-safe data store supporting concurrent reads and exclusive writes.

Requirements
1. Create a shared data structure.
2. Implement a readData() function.
3. Implement a writeData() function.
4. Use shared locks for reading.
5. Use exclusive locks for writing.
6. Create multiple reader and writer threads.
7. Demonstrate correct data access and explain possible writer-starvation considerations.
*/