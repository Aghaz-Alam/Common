/*
Problem 19: Lock Multiple Mutexes Safely
File: 19_Lock_Multiple_Mutexes.cpp

Concepts: Multiple Mutexes, std::lock(), std::adopt_lock, Deadlock Avoidance.

Problem Statement

Create a program that requires two mutexes to protect two shared resources.

Requirements
1. Declare two mutexes.
2. Create two worker threads.
3. Demonstrate acquiring both mutexes using std::lock().
4. Use std::lock_guard with std::adopt_lock or an appropriate unique_lock approach to manage the acquired locks.
5. Protect the shared resources.
6. Release both mutexes safely.
7. Explain how std::lock() helps avoid deadlock when acquiring multiple mutexes.
*/