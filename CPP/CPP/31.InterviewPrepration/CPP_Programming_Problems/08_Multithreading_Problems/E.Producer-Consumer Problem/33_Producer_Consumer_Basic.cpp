/*
Problem 33: Producer-Consumer Using One Producer and One Consumer
File: 33_Producer_Consumer_Basic.cpp

Concepts: Producer-Consumer, Mutex, Condition Variable, Shared Queue.

Problem Statement

Implement a producer-consumer system using one producer and one consumer thread.

Requirements
1. Create a shared std::queue<int>.
2. Create a mutex and condition variable.
3. Implement a producer function that generates integer values.
4. Insert generated values into the queue.
5. Implement a consumer function that retrieves values.
6. Protect queue operations using a mutex.
7. Notify the consumer whenever an item is produced.
8. Ensure the consumer waits when the queue is empty.
*/