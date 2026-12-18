/*
Problem 53: Thread-Safe Singleton
File: 53_Thread_Safe_Singleton.cpp

Concepts: Singleton Pattern, Static Local Variables, Thread-Safe Initialization, std::call_once.

Problem Statement

Create a Singleton class that guarantees only one instance is created when accessed by multiple threads.

Requirements
1. Create a class named Singleton.
2. Make the constructor private.
3. Delete the copy constructor and copy assignment operator.
4. Implement a static getInstance() function.
5. Create multiple threads accessing the instance.
6. Verify that all threads receive the same instance address.
7. Explain how C++11 guarantees thread-safe initialization of function-local static variables.
*/