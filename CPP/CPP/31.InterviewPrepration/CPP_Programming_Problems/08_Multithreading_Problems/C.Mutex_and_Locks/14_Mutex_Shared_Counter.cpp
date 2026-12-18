/*
Problem 14: Protect Shared Data Using Mutex
File: 14_Mutex_Shared_Counter.cpp

Concepts: std::mutex, lock(), unlock(), Critical Section.

Problem Statement

Protect a shared counter from concurrent modification using a mutex.

Requirements
1. Declare a shared integer counter.
2. Create a global or shared std::mutex.
3. Create multiple worker threads.
4. Lock the mutex before incrementing the counter.
5. Unlock the mutex after modification.
6. Join all threads.
7. Verify that the final counter equals the expected value.
*/