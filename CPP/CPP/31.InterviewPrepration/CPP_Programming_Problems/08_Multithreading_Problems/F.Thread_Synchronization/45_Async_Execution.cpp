/*
Problem 45: Asynchronous Execution Using std::async
File: 45_Async_Execution.cpp

Concepts: std::async, std::future, std::launch::async.

Problem Statement

Execute a computational task asynchronously and retrieve its result.

Requirements
1. Create a function that performs a calculation.
2. Execute the function using std::async.
3. Use std::launch::async to request asynchronous execution.
4. Store the result in a future.
5. Perform another operation in the main thread.
6. Retrieve the result using future.get().
7. Compare std::async with manually creating a std::thread.
*/