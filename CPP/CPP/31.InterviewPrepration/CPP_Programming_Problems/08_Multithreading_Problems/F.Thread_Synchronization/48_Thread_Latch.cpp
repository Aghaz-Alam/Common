/*
Problem 48: Synchronize Threads Using std::latch
File: 48_Thread_Latch.cpp

Concepts: std::latch, Countdown Synchronization, One-Time Coordination.

Problem Statement

Create a main thread that waits for multiple initialization tasks to complete.

Requirements
1. Create a latch initialized with the number of worker threads.
2. Start multiple worker threads.
3. Let every worker perform an initialization task.
4. Call count_down() when initialization completes.
5. Make the main thread wait using wait().
6. Continue main-thread execution after all workers complete.
7. Explain how a latch differs from a barrier.
*/