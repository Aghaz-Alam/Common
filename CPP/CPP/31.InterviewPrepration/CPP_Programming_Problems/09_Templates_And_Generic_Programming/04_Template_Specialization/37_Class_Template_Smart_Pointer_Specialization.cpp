/*
Problem 37: Template Specialization for Smart Pointers
File: 37_Class_Template_Smart_Pointer_Specialization.cpp
Concepts: Template specialization, smart pointers, type traits.

Problem Statement
Create a generic utility that identifies and handles smart-pointer types differently from ordinary data types.

Requirements:
1. Create a generic implementation for normal types.
2. Create a specialized implementation for std::unique_ptr.
3. Handle null and non-null pointers.
4. Demonstrate ownership transfer and access to the managed object.
*/