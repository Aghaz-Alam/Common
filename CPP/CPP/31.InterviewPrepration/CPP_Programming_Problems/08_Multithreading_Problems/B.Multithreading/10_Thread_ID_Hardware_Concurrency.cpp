/*
Problem 10: Thread ID and Hardware Concurrency
File: 10_Thread_ID_Hardware_Concurrency.cpp

Concepts: get_id(), std::this_thread, hardware_concurrency().

Problem Statement

Create a program that displays thread identification and hardware concurrency information.

Requirements
1. Create multiple threads.
2. Retrieve their IDs using get_id().
3. Retrieve the current thread ID using std::this_thread::get_id().
4. Display the main thread ID.
5. Display the number of hardware concurrency units reported by the implementation.
6. Explain that hardware_concurrency() may return zero when the value is unknown.
*/