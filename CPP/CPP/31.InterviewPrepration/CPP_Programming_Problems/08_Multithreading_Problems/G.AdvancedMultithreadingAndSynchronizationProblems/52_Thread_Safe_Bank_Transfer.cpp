/*
Problem 52: Transfer Money Between Two Bank Accounts
File: 52_Thread_Safe_Bank_Transfer.cpp

Concepts: Multiple Mutexes, std::lock(), scoped_lock, Deadlock Prevention.

Problem Statement

Create a system that transfers money between two bank accounts concurrently.

Requirements
1. Create two BankAccount objects.
2. Implement a transfer operation.
3. Lock both account mutexes before modifying balances.
4. Deduct money from the source account.
5. Add money to the destination account.
6. Prevent deadlock when transfers happen in opposite directions.
7. Verify that the combined account balance remains unchanged.
8. Display the final balances.
*/