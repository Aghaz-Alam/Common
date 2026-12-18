/*
Problem 50: Thread Synchronization Using Atomic Wait and Notify
File: 50_Atomic_Wait_Notify.cpp

Concepts: atomic::wait(), notify_one(), notify_all(), Atomic Synchronization.

Problem Statement

Synchronize two threads using atomic wait and notification operations.

Requirements
1. Declare a shared atomic variable.
2. Create a waiting thread.
3. Make the waiting thread call wait() while the value remains unchanged.
4. Update the atomic value in another thread.
5. Notify the waiting thread using notify_one().
6. Display the execution sequence.
7. Compare atomic wait/notify with condition variables.
*/