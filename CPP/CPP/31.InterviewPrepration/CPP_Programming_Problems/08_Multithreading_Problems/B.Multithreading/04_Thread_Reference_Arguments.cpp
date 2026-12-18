/*
Problem 4: Pass Arguments by Reference
File: 04_Thread_Reference_Arguments.cpp

Concepts: std::ref, Reference Passing, Shared Variables.

Problem Statement

Create a thread that modifies a variable declared in the main function.

Requirements
1. Declare an integer variable in main().
2. Create a function accepting an integer reference.
3. Pass the variable to the thread using std::ref().
4. Modify the variable inside the worker thread.
5. Join the thread.
6. Display the modified value.
7. Explain why std::ref() is needed for reference argument passing.
*/