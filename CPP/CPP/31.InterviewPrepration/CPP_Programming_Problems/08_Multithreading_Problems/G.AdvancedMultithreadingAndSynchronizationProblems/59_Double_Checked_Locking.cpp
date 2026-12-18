/*
Problem 59: Double-Checked Locking
File: 59_Double_Checked_Locking.cpp

Concepts: Mutex, Atomic Variables, Lazy Initialization, Memory Ordering.

Problem Statement

Demonstrate thread-safe lazy initialization using double-checked locking.

Requirements
1. Create a shared resource that should be initialized only once.
2. Use an atomic pointer or another correctly synchronized state.
3. Check whether initialization has already occurred.
4. Acquire a mutex when initialization may be required.
5. Check the initialization state again while holding the mutex.
6. Initialize the resource safely.
7. Explain why an ordinary unsynchronized boolean check is incorrect.
8. Compare this approach with std::call_once.
*/