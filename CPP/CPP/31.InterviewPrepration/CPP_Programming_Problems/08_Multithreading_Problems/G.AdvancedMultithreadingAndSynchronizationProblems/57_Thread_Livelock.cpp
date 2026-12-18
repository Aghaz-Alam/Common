/*
Problem 57: Understand Livelock
File: 57_Thread_Livelock.cpp

Concepts: Livelock, Retry Logic, Resource Contention, Synchronization.

Problem Statement

Create a scenario demonstrating livelock between two threads.

Requirements
1. Create two threads competing for two resources.
2. Make each thread repeatedly release and retry resource acquisition.
3. Demonstrate that both threads remain active but fail to complete their work.
4. Explain how livelock differs from deadlock.
5. Introduce a randomized backoff or other retry strategy.
6. Demonstrate how the revised approach can reduce livelock.
*/