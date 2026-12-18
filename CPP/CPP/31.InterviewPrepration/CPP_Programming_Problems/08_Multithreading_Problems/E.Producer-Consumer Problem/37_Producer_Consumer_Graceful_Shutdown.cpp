/*
Problem 37: Producer-Consumer with Graceful Shutdown
File: 37_Producer_Consumer_Graceful_Shutdown.cpp

Concepts: Producer-Consumer, Shutdown Flag, Condition Variable, Thread Lifecycle.

Problem Statement

Implement a producer-consumer system that supports graceful shutdown.

Requirements
1. Create a bounded shared buffer.
2. Create producer and consumer threads.
3. Maintain a shared shutdown flag.
4. Stop producing new items when shutdown is requested.
5. Allow the consumer to process remaining buffered items.
6. Notify all waiting threads when shutdown begins.
7. Join every thread.
8. Ensure no thread remains blocked indefinitely.
*/