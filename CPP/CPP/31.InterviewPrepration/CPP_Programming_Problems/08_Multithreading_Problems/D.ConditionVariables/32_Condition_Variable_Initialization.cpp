/*
Problem 32: One-Time Initialization Using Condition Variable
File: 32_Condition_Variable_Initialization.cpp

Concepts: Condition Variable, Initialization State, Thread Synchronization.

Problem Statement

Create a system in which worker threads wait until initialization is complete.

Requirements
1. Declare a shared initialization flag.
2. Create multiple worker threads.
3. Make every worker wait until initialization is complete.
4. Create an initialization thread.
5. Perform the initialization operation.
6. Update the initialization flag while holding the mutex.
7. Notify all waiting workers.
Interview extension: Compare this design with std::call_once and std::once_flag.
*/