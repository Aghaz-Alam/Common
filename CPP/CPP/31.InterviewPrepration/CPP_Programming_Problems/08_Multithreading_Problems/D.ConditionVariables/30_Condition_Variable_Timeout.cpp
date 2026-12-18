/*
Problem 30: Condition Variable with Timeout
File: 30_Condition_Variable_Timeout.cpp

Concepts: wait_for(), wait_until(), Timed Waiting.

Problem Statement

Create a thread that waits for a condition only for a specified duration.

Requirements
1. Declare a mutex and condition variable.
2. Create a waiting thread.
3. Use wait_for() with a time duration.
4. Notify the waiting thread before the timeout in one test.
5. Allow the wait to time out in another test.
6. Display whether the condition was satisfied or the timeout occurred.
7. Explain how timed waiting differs from normal waiting.
*/