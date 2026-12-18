/*
Problem 44: Synchronization Using Shared Future
File: 44_Shared_Future.cpp

Concepts: std::shared_future, std::promise, Multiple Consumers.

Problem Statement

Share a result produced by one thread with multiple waiting threads.

Requirements
1. Create a promise and obtain its future.
2. Convert the future into a shared_future.
3. Create multiple consumer threads.
4. Let all consumers wait for the result.
5. Set the result from a producer thread.
6. Retrieve the same result from multiple consumers.
7. Compare future and shared_future.
*/