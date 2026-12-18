/*
Problem 51: Thread-Safe Bank Account
File: 51_Thread_Safe_Bank_Account.cpp

Concepts: Mutex, lock_guard, Critical Section, Shared Resource Protection.

Problem Statement

Create a bank account that supports concurrent deposits and withdrawals from multiple threads.

Requirements
1. Create a BankAccount class containing a private balance.
2. Implement deposit() and withdraw().
3. Protect balance modifications using a mutex.
4. Prevent withdrawals exceeding the available balance.
5. Create multiple deposit and withdrawal threads.
6. Join all threads.
7. Display the final balance.
8. Ensure the account balance never becomes corrupted.
*/