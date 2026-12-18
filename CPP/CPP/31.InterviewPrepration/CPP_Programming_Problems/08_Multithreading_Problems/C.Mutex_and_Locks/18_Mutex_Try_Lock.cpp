/*
Problem 18: Use try_lock
File: 18_Mutex_Try_Lock.cpp

Concepts: try_lock(), Non-Blocking Lock Acquisition, Mutex.

Problem Statement

Create two threads that attempt to acquire the same mutex using try_lock().

Requirements
1. Create a shared mutex.
2. Create two worker threads.
3. Attempt to acquire the mutex using try_lock().
4. If successful, execute the protected operation.
5. If unsuccessful, display a message indicating that the mutex is busy.
6. Release the mutex after completing the operation.
7. Explain the difference between lock() and try_lock().
*/