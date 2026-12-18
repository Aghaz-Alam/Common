/*
Problem 34: Producer-Consumer with Bounded Buffer
File: 34_Producer_Consumer_Bounded_Buffer.cpp

Concepts: Bounded Buffer, Queue, Mutex, Two Condition Variables.

Problem Statement

Implement a producer-consumer system with a fixed-size buffer.

Requirements
1. Create a queue with a maximum capacity.
2. Create one producer and one consumer.
3. The producer must wait when the buffer is full.
4. The consumer must wait when the buffer is empty.
5. Use separate condition variables for not-full and not-empty conditions.
6. Notify the consumer after inserting an item.
7. Notify the producer after removing an item.
8. Use predicate-based waiting.
9. Display the buffer operations.
*/