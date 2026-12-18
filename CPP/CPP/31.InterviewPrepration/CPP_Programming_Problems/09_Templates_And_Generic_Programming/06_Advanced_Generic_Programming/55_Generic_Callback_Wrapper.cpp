/*
Problem 55: Generic Callback Wrapper
File: 55_Generic_Callback_Wrapper.cpp
Concepts: Function templates, perfect forwarding, callable objects.

Problem Statement
Create a generic callback wrapper that accepts and executes any callable with its arguments.

Requirements:
1. Accept a callable object.
2. Accept a variable number of arguments.
3. Use perfect forwarding.
4. Preserve the return type of the callable.
5. Handle both void and non-void return types.
*/