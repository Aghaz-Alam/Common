/*
Problem 13: Race Condition Without Mutex
File: 13_Race_Condition_Without_Mutex.cpp

Concepts: Shared Variables, Race Condition, Concurrent Access, Data Race.

Problem Statement

Create a program demonstrating a race condition when multiple threads modify a shared variable.

Requirements
1. Declare a shared integer counter.
2. Create multiple worker threads.
3. Increment the counter inside each thread.
4. Execute a large number of increments.
5. Join all threads.
6. Compare the final counter value with the expected value.
7. Explain why unsynchronized concurrent modifications cause a data race and undefined behavior.
*/