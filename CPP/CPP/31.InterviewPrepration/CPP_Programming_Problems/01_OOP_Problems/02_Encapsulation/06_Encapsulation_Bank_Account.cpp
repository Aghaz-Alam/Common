/*
Problem 6: Bank Account — Data Protection
File: 06_Encapsulation_Bank_Account.cpp

Concepts: Encapsulation, Private Members, Public Member Functions, Data Hiding.

Problem Statement

Create a BankAccount class that protects account information using encapsulation.

Requirements
1. Declare accountNumber, accountHolder, and balance as private members.
2. Provide public functions to deposit and withdraw money.
3. Prevent deposits of zero or negative amounts.
4. Prevent withdrawals exceeding the available balance.
5. Provide a public function to retrieve the account balance.
6. Display account information without directly accessing private members.
*/


#include <iostream>
#include <string>
using namespace std;

class BankAccount
{
private:
    // Private data members
    int accountNumber;
    string accountHolder;
    double balance;

public:

    // Parameterized Constructor
    BankAccount(int accNo, string holder, double initialBalance)
    {
        accountNumber = accNo;
        accountHolder = holder;

        if (initialBalance >= 0)
        {
            balance = initialBalance;
        }
        else
        {
            balance = 0;
        }
    }

    // Function to deposit money
    void deposit(double amount)
    {
        if (amount <= 0)
        {
            cout << "Invalid deposit amount!" << endl;
            return;
        }

        balance += amount;

        cout << "Amount Deposited: " << amount << endl;
        cout << "Deposit Successful!" << endl;
    }

    // Function to withdraw money
    void withdraw(double amount)
    {
        if (amount <= 0)
        {
            cout << "Invalid withdrawal amount!" << endl;
            return;
        }

        if (amount > balance)
        {
            cout << "Insufficient Balance!" << endl;
            return;
        }

        balance -= amount;

        cout << "Amount Withdrawn: " << amount << endl;
        cout << "Withdrawal Successful!" << endl;
    }

    // Function to retrieve account balance
    double getBalance() const
    {
        return balance;
    }

    // Function to display account information
    void displayAccountDetails() const
    {
        cout << "\n===== Bank Account Details =====" << endl;
        cout << "Account Number : " << accountNumber << endl;
        cout << "Account Holder : " << accountHolder << endl;
        cout << "Balance        : " << getBalance() << endl;
    }
};

int main()
{
    // Create a bank account object
    BankAccount account1(101, "Rahul", 50000);

    // Display initial account details
    account1.displayAccountDetails();

    // Deposit money
    cout << "\n===== Deposit Operation =====" << endl;
    account1.deposit(10000);

    // Attempt invalid deposit
    cout << "\n===== Invalid Deposit =====" << endl;
    account1.deposit(-500);

    // Withdraw money
    cout << "\n===== Withdrawal Operation =====" << endl;
    account1.withdraw(15000);

    // Attempt withdrawal exceeding balance
    cout << "\n===== Insufficient Balance Test =====" << endl;
    account1.withdraw(60000);

    // Attempt invalid withdrawal
    cout << "\n===== Invalid Withdrawal =====" << endl;
    account1.withdraw(0);

    // Display final account details
    account1.displayAccountDetails();

    return 0;
}
/*
Example Output:
===== Bank Account Details =====
Account Number : 101
Account Holder : Rahul
Balance        : 50000

===== Deposit Operation =====
Amount Deposited: 10000
Deposit Successful!

===== Invalid Deposit =====
Invalid deposit amount!

===== Withdrawal Operation =====
Amount Withdrawn: 15000
Withdrawal Successful!

===== Insufficient Balance Test =====
Insufficient Balance!

===== Invalid Withdrawal =====
Invalid withdrawal amount!

===== Bank Account Details =====
Account Number : 101
Account Holder : Rahul
Balance        : 45000
*/