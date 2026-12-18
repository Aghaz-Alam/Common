/*
Problem 29: Condition Variable with Multiple Waiting Threads
File: 29_Condition_Variable_Multiple_Waiters.cpp

Concepts: Multiple Waiting Threads, notify_one(), notify_all().

Problem Statement

Create multiple threads waiting for a shared condition.

Requirements
1. Create a condition variable and mutex.
2. Create multiple waiting threads.
3. Make every thread wait for a shared condition.
4. Update the condition in the main thread.
5. Use notify_one() and observe that one eligible waiter is notified.
6. Use notify_all() to notify all waiting threads.
7. Ensure the condition is checked using a predicate.
*/