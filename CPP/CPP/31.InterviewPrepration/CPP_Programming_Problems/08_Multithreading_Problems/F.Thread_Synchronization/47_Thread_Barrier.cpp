/*
Problem 47: Synchronize Threads Using std::barrier
File: 47_Thread_Barrier.cpp

Concepts: std::barrier, Thread Coordination, Synchronization Point.

Problem Statement

Create multiple worker threads that must all reach a synchronization point before proceeding.

Requirements
1. Create multiple worker threads.
2. Initialize a barrier with the expected participant count.
3. Let every worker perform an initial task.
4. Make each worker arrive at the barrier.
5. Prevent workers from proceeding beyond the barrier until all participants arrive.
6. Execute a second phase after synchronization.
7. Display the execution order.
*/