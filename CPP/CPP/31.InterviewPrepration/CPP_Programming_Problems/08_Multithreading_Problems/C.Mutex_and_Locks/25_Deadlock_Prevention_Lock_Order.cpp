/*
Problem 25: Prevent Deadlock Using Consistent Lock Ordering
File: 25_Deadlock_Prevention_Lock_Order.cpp

Concepts: Deadlock Prevention, Lock Ordering, Multiple Mutexes.

Problem Statement

Modify a program with two shared mutexes to prevent deadlock.

Requirements
1. Declare two mutexes.
2. Create multiple worker threads.
3. Define a consistent order for acquiring mutexes.
4. Ensure every thread follows the same lock order.
5. Protect both shared resources.
6. Join all threads.
7. Explain how consistent lock ordering prevents circular wait.
*/