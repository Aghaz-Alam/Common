/*
Problem 36: Producer-Consumer Using std::deque
File: 36_Producer_Consumer_Deque.cpp

Concepts: std::deque, Mutex, Condition Variable, FIFO Processing.

Problem Statement

Implement a producer-consumer system using a deque as the shared buffer.

Requirements
1. Create a shared std::deque<int>.
2. Insert produced items at the back.
3. Consume items from the front.
4. Maintain a maximum buffer capacity.
5. Use a mutex to protect deque operations.
6. Use condition variables for empty and full conditions.
7. Display the producer and consumer operations.
*/