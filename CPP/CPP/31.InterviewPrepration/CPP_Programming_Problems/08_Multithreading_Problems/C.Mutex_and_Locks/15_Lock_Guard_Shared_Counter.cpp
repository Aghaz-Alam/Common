/*
Problem 15: Use lock_guard for Automatic Lock Management
File: 15_Lock_Guard_Shared_Counter.cpp

Concepts: std::lock_guard, RAII, Mutex Ownership, Automatic Unlocking.

Problem Statement

Protect a shared counter using std::lock_guard.

Requirements
1. Declare a shared counter and mutex.
2. Create multiple worker threads.
3. Use std::lock_guard<std::mutex> to protect the critical section.
4. Increment the shared counter.
5. Join all threads.
6. Display the final counter.
7. Demonstrate automatic unlocking when the lock guard goes out of scope.
*/