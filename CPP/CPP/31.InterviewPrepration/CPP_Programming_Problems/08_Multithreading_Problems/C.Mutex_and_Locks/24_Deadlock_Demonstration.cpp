/*
Problem 24: Deadlock Demonstration
File: 24_Deadlock_Demonstration.cpp

Concepts: Deadlock, Multiple Mutexes, Circular Wait, Resource Locking.

Problem Statement
Create a program demonstrating how deadlock can occur when two threads acquire mutexes in different orders.

Requirements
1. Create two mutexes.
2. Create two worker threads.
3. Let the first thread acquire mutex A and then attempt mutex B.
4. Let the second thread acquire mutex B and then attempt mutex A.
5. Explain the circular waiting condition.
6. Describe why both threads may remain blocked.
7. Keep the deadlocking demonstration isolated from the normal executable path, or use a controlled timeout/safe test harness.
*/