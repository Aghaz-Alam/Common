/*
Problem 38: Producer-Consumer Using Semaphores
File: 38_Producer_Consumer_Semaphore.cpp

Concepts: Counting Semaphore, Mutex, Empty Slots, Filled Slots.

Problem Statement

Implement the bounded-buffer producer-consumer problem using semaphores.

Requirements
1. Create a fixed-size buffer.
2. Use a counting semaphore to track empty slots.
3. Use another counting semaphore to track available items.
4. Use a mutex to protect buffer modifications.
5. The producer must acquire an empty-slot permit before inserting.
6. The consumer must acquire an available-item permit before removing.
7. Release the corresponding semaphore after each operation.
8. Display all buffer operations.
*/