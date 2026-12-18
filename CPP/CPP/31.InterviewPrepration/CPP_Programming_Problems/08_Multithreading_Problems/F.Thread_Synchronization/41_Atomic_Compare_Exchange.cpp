/*
Problem 41: Atomic Compare and Exchange
File: 41_Atomic_Compare_Exchange.cpp

Concepts: compare_exchange_weak(), compare_exchange_strong(), Compare-and-Swap.

Problem Statement

Create a program demonstrating atomic compare-and-exchange operations.

Requirements
1. Declare an atomic integer.
2. Define an expected value.
3. Attempt to update the atomic variable using compare_exchange_strong().
4. Display whether the operation succeeded.
5. Demonstrate compare_exchange_weak() in a retry loop.
6. Explain how the expected value is updated after a failed comparison.
7. Compare atomic compare-and-exchange with ordinary assignment.
*/