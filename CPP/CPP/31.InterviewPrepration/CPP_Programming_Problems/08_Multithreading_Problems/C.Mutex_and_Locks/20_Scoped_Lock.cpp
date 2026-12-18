/*
Problem 20: Use scoped_lock
File: 20_Scoped_Lock.cpp

Concepts: std::scoped_lock, Multiple Mutexes, RAII, Deadlock Avoidance.

Problem Statement

Protect two shared resources using std::scoped_lock.

Requirements
1. Declare two mutexes.
2. Create a function that requires both resources.
3. Use std::scoped_lock to lock both mutexes together.
4. Modify the protected resources.
5. Create multiple threads that call the function.
6. Demonstrate automatic unlocking.
7. Compare scoped_lock with lock_guard and unique_lock.
*/