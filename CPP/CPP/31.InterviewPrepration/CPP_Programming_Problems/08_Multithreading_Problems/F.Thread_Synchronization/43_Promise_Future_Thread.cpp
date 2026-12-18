/*
Problem 43: Synchronization Using Promise and Future
File: 43_Promise_Future_Thread.cpp

Concepts: std::promise, std::future, Inter-Thread Communication.

Problem Statement

Transfer a result from a worker thread to the main thread using a promise and future.

Requirements
1. Create a std::promise<int>.
2. Obtain the associated future using get_future().
3. Pass the promise to a worker thread.
4. Calculate a value inside the worker thread.
5. Set the result using set_value().
6. Retrieve the result using future.get().
7. Explain how promises and futures provide one-time result communication.
*/