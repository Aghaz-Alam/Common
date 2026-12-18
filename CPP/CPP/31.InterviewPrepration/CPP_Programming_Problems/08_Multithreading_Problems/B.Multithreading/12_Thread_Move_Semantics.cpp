/*
Problem 12: Thread Move Semantics
File: 12_Thread_Move_Semantics.cpp

Concepts: Move Constructor, Move Assignment, std::move, Thread Ownership.

Problem Statement

Demonstrate moving ownership of a thread object.

Requirements
1. Create a thread object.
2. Transfer its ownership to another thread object using std::move().
3. Display the joinable state of both objects.
4. Join the thread using the new owner.
5. Demonstrate that thread objects cannot be copied.
6. Explain why std::thread is a move-only type.
*/