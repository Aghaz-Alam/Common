/*
Problem 60: Concurrent Data Processing
File: 60_Concurrent_Data_Processing.cpp

Concepts: Multiple Threads, Shared Data, Synchronization, Atomic Counter, Parallel Processing.

Problem Statement

Process a large collection of sensor readings using multiple threads.

Requirements
1. Create a large vector of sensor readings.
2. Divide the data into multiple independent ranges.
3. Create worker threads to process different ranges.
4. Calculate the sum, minimum, and maximum for each range.
5. Combine the partial results safely.
6. Use mutexes or futures to collect results.
7. Compare single-threaded and multithreaded execution.
8. Explain the impact of thread creation overhead and workload size.
*/