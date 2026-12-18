/*
Problem 28: Condition Variable with Predicate
File: 28_Condition_Variable_Predicate.cpp

Concepts: Predicate-Based Waiting, Spurious Wakeups, wait().

Problem Statement

Implement condition-variable synchronization using a predicate.

Requirements
1. Declare a shared boolean condition.
2. Create a waiting thread.
3. Use cv.wait(lock, predicate).
4. Create a notifying thread.
5. Update the condition while holding the mutex.
6. Notify the waiting thread.
7. Explain why predicate-based waiting handles spurious wakeups.
*/