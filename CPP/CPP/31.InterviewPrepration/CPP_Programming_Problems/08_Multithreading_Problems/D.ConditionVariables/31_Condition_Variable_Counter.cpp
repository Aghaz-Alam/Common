/*
Problem 31: Condition Variable with a Counter
File: 31_Condition_Variable_Counter.cpp

Concepts: Condition Variable, Mutex, Shared Counter, Predicate.

Problem Statement

Create two threads where one waits until a shared counter reaches a specified value.

Requirements
1. Declare a shared integer counter.
2. Create a worker thread that waits for the counter to reach a target.
3. Create another thread that increments the counter.
4. Protect the counter using a mutex.
5. Notify the waiting thread when the target is reached.
6. Use a predicate in the wait operation.
7. Display the counter value when the waiting thread resumes.
*/