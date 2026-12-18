/*
Problem 54: Thread-Safe Queue
File: 54_Thread_Safe_Queue.cpp

Concepts: Queue, Mutex, Condition Variable, unique_lock, Encapsulation.

Problem Statement

Implement a reusable thread-safe queue that supports concurrent insertion and removal.

Requirements
1. Create a class named ThreadSafeQueue.
2. Maintain a private queue.
3. Implement push() to insert elements.
4. Implement blocking pop() to retrieve elements.
5. Protect all queue operations using a mutex.
6. Use a condition variable to wait when the queue is empty.
7. Implement tryPop() for non-blocking retrieval.
8. Add a shutdown mechanism to wake waiting consumers.
9. Demonstrate the queue using multiple producer and consumer threads.
*/