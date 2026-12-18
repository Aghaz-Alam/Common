/*
Problem 56: Detect and Explain Starvation
File: 56_Thread_Starvation.cpp

Concepts: Starvation, Mutex Contention, Thread Scheduling, Fairness.

Problem Statement

Create a scenario that demonstrates how a thread may repeatedly fail to acquire a shared resource.

Requirements
1. Create multiple worker threads.
2. Make them compete for a shared resource.
3. Introduce a long-running critical section.
4. Observe whether some threads get significantly fewer opportunities.
5. Explain starvation and unfair scheduling.
6. Discuss techniques to improve fairness.
7. Compare starvation with deadlock.
Note: Do not assume that std::mutex guarantees FIFO lock acquisition or fairness.
*/