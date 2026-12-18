/*
Problem 35: Multiple Producers and Multiple Consumers
File: 35_Producer_Consumer_Multiple_Threads.cpp

Concepts: Multiple Producers, Multiple Consumers, Shared Queue, Thread Synchronization.

Problem Statement

Implement a producer-consumer system with multiple producer and consumer threads.

Requirements
1. Create a shared bounded queue.
2. Create multiple producer threads.
3. Create multiple consumer threads.
4. Protect shared queue operations using a mutex.
5. Use condition variables to manage full and empty conditions.
6. Ensure every produced item is consumed exactly once.
7. Prevent concurrent access to the queue.
8. Join all worker threads.
9. Display the total number of produced and consumed items.
*/