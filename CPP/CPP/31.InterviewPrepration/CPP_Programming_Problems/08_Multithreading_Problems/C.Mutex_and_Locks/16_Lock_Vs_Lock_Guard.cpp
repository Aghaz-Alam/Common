/*
Problem 16: Demonstrate the Difference Between lock() and lock_guard
File: 16_Lock_Vs_Lock_Guard.cpp

Concepts: Manual Mutex Locking, RAII, Exception Safety.

Problem Statement

Compare manual mutex locking with RAII-based mutex locking.

Requirements
1. Create a shared variable and mutex.
2. Implement one function using lock() and unlock().
3. Implement another function using lock_guard.
4. Protect both critical sections.
5. Demonstrate the risk of failing to unlock a mutex on an early return or exception.
6. Explain why RAII-based locking is safer.
*/