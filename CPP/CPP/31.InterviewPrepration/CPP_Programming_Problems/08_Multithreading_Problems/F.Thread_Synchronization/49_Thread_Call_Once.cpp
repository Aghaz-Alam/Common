/*
Problem 49: Synchronization Using std::call_once
File: 49_Thread_Call_Once.cpp

Concepts: std::once_flag, std::call_once, Thread-Safe Initialization.

Problem Statement

Ensure a shared initialization function executes only once, even when called by multiple threads.

Requirements
1. Declare a std::once_flag.
2. Create an initialization function.
3. Create multiple worker threads.
4. Call the initialization function using std::call_once.
5. Demonstrate that initialization happens only once.
6. Display how many times the initialization function executes.
7. Explain how call_once differs from a manually managed mutex and boolean flag.
*/