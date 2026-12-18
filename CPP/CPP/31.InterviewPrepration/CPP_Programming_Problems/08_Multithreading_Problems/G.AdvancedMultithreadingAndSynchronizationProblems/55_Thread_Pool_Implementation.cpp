/*
Problem 55: Thread Pool Implementation
File: 55_Thread_Pool_Implementation.cpp

Concepts: Thread Pool, Worker Threads, Task Queue, Mutex, Condition Variable, Futures.

Problem Statement

Implement a basic thread pool that manages a fixed number of worker threads and executes submitted tasks.

Requirements
1. Create a ThreadPool class.
2. Accept the number of worker threads through the constructor.
3. Create and maintain a collection of worker threads.
4. Maintain a shared task queue.
5. Protect the task queue using a mutex.
6. Use a condition variable to wake workers when tasks are available.
7. Implement a submit() function to add tasks.
8. Return task results using std::future.
9. Implement a graceful shutdown mechanism.
10. Ensure all worker threads are joined when the thread pool is destroyed.
*/