/*
Problem 39: Producer-Consumer Using a Custom Buffer Class
File: 39_Producer_Consumer_Custom_Buffer.cpp

Concepts: Class Encapsulation, Mutex, Condition Variables, RAII, Thread Safety.

Problem Statement

Create a reusable thread-safe bounded buffer class.

Requirements
1. Create a class named ThreadSafeBuffer.
2. Store elements internally using a queue or deque.
3. Maintain a configurable maximum capacity.
4. Implement push() to insert an element.
5. Implement pop() to retrieve an element.
6. Use mutexes and condition variables internally.
7. Implement a shutdown mechanism.
8. Prevent direct access to the internal queue.
9. Demonstrate the class using multiple producers and consumers.
*/