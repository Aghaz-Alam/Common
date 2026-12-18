/*
Problem 22: Timed Mutex
File: 22_Timed_Mutex.cpp

Concepts: std::timed_mutex, try_lock_for(), try_lock_until().

Problem Statement

Create a program that attempts to acquire a mutex within a specified time limit.

Requirements
1. Declare a std::timed_mutex.
2. Create two worker threads.
3. Let one thread hold the mutex for a specified duration.
4. Let another thread attempt to acquire it using try_lock_for().
5. Display whether the lock was acquired.
6. Demonstrate try_lock_until().
7. Explain the difference between a normal mutex and a timed mutex.
*/