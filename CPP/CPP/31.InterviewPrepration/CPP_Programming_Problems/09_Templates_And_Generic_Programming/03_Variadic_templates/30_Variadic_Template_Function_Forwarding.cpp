/*
Problem 30: Variadic Template for Function Arguments
File: 30_Variadic_Template_Function_Forwarding.cpp
Concepts: Perfect forwarding, forwarding references, std::forward.

Problem Statement
Create a generic wrapper function that accepts any number of arguments and forwards them to another function.

Requirements:
1. Create a function template with a parameter pack.
2. Use forwarding references.
3. Forward arguments using std::forward.
4. Preserve the value categories of the arguments.
5. Test with lvalues, rvalues and move-only objects.
*/