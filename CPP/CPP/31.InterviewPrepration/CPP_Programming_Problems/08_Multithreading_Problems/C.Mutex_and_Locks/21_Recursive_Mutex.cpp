/*
Problem 21: Recursive Mutex
File: 21_Recursive_Mutex.cpp

Concepts: std::recursive_mutex, Recursive Function Calls, Reentrant Locking.

Problem Statement

Create a program demonstrating a recursive mutex.

Requirements
1. Declare a std::recursive_mutex.
2. Create a function that acquires the mutex.
3. Call the same function recursively.
4. Acquire the same mutex again from the same thread.
5. Release the mutex as recursive calls return.
6. Display the execution sequence.
7. Compare recursive_mutex with a normal mutex.
*/