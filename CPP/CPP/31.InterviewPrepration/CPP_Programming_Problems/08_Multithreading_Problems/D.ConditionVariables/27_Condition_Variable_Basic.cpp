/*
Problem 27: Basic Condition Variable
File: 27_Condition_Variable_Basic.cpp

Concepts: std::condition_variable, wait(), notify_one(), unique_lock.

Problem Statement

Create two threads where one thread waits for a signal from another thread.

Requirements
1. Declare a mutex and condition variable.
2. Declare a shared boolean flag.
3. Create a waiting thread.
4. Use std::unique_lock with condition_variable::wait().
5. Create another thread that changes the flag.
6. Notify the waiting thread using notify_one().
7. Display the order of execution.
*/