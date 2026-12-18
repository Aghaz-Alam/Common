/*
Problem 25: Friend Function — Bank Account
File: 25_Friend_Function_Bank_Account.cpp

Concepts: Friend Functions, Private Member Access, Encapsulation.

Problem Statement
Create a BankAccount class that demonstrates the use of a friend function.

Requirements
1. Declare account balance as a private member.
2. Declare a friend function compareBalance().
3. Pass two bank account objects to the friend function.
4. Compare their private balances.
5. Display which account has the higher balance.
6. Demonstrate how a friend function accesses private class members.
*/

#include <iostream>

class BankAccount {
private:
    double balance;

public:
    // Parameterized constructor
    BankAccount(double b) : balance(b) {}

    // Friend function declaration
    friend void compareBalance(const BankAccount& acc1,
                               const BankAccount& acc2);
};

// Friend function definition
void compareBalance(const BankAccount& acc1,
                    const BankAccount& acc2) {

    if (acc1.balance > acc2.balance) {
        std::cout << "Account 1 has a higher balance." << std::endl;
    }
    else if (acc2.balance > acc1.balance) {
        std::cout << "Account 2 has a higher balance." << std::endl;
    }
    else {
        std::cout << "Both accounts have equal balances." << std::endl;
    }
}

int main() {
    // Creating bank account objects
    BankAccount account1(50000);
    BankAccount account2(75000);

    // Calling friend function
    compareBalance(account1, account2);

    return 0;
}
/*
Expected Output:
Account 2 has a higher balance.
*/