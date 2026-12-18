/*
Problem 8: Thread Join vs Detach
File: 08_Thread_Join_Vs_Detach.cpp

Concepts: join(), detach(), Thread Lifecycle, Thread Ownership.

Problem Statement

Demonstrate the difference between joining and detaching a thread.

Requirements
1. Create a worker function.
2. Start a thread and execute the worker function.
3. Demonstrate join() in one scenario.
4. Demonstrate detach() in another scenario.
5. Display messages from the main and worker threads.
6. Explain what happens when the main function exits.
7. Ensure detached threads do not access objects whose lifetimes have ended.
*/