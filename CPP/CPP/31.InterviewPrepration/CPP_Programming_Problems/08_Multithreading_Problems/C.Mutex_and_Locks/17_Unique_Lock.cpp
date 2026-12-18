/*
Problem 17: Use unique_lock
File: 17_Unique_Lock.cpp

Concepts: std::unique_lock, RAII, Deferred Locking, Manual Unlocking.

Problem Statement

Create a program demonstrating flexible mutex management using std::unique_lock.

Requirements
1. Create a shared variable and mutex.
2. Use std::unique_lock<std::mutex> to acquire the mutex.
3. Demonstrate normal automatic locking.
4. Demonstrate deferred locking using std::defer_lock.
5. Acquire the lock later using lock().
6. Demonstrate manual unlocking using unlock().
7. Explain the difference between lock_guard and unique_lock.
*/