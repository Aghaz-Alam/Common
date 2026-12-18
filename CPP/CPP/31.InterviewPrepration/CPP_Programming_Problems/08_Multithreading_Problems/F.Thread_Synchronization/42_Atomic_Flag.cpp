/*
Problem 42: Atomic Flag — Thread Coordination
File: 42_Atomic_Flag.cpp

Concepts: std::atomic_flag, test_and_set(), clear(), Spinlock.

Problem Statement

Create a simple synchronization mechanism using an atomic flag.

Requirements
1. Declare a std::atomic_flag.
2. Create multiple worker threads.
3. Use test_and_set() to attempt to acquire the flag.
4. Allow only one thread into the protected section.
5. Use clear() to release the flag.
6. Display thread execution messages.
7. Explain how a spinlock differs from a mutex.
*/