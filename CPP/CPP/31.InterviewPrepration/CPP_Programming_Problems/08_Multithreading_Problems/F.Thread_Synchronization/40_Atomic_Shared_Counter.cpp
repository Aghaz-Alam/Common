/*
Problem 40: Synchronize Threads Using Atomic Variables
File: 40_Atomic_Shared_Counter.cpp

Concepts: std::atomic, Atomic Operations, Race Condition Prevention.

Problem Statement

Implement a shared counter using atomic variables.

Requirements
1. Declare a shared std::atomic<int> counter.
2. Create multiple worker threads.
3. Increment the counter using fetch_add() or atomic increment.
4. Join all threads.
5. Display the final counter.
6. Compare the atomic solution with the mutex-protected solution.
7. Explain why atomic operations prevent data races on the counter.
*/