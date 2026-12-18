/*
Problem 23: Shared Mutex — Reader and Writer
File: 23_Shared_Mutex_Read_Write.cpp

Concepts: std::shared_mutex, Shared Lock, Exclusive Lock, Readers-Writers Problem.

Problem Statement

Create a shared data system that allows multiple readers but only one writer at a time.

Requirements
1. Declare a shared data variable.
2. Protect it using std::shared_mutex.
3. Implement a reader function using std::shared_lock.
4. Implement a writer function using std::unique_lock.
5. Allow multiple readers to access data concurrently.
6. Prevent readers from accessing data while a writer holds the exclusive lock.
7. Display the reading and writing operations.
*/