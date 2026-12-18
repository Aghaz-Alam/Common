/*
Problem 21: ATM System — Abstraction
File: 21_Abstraction_ATM.cpp

Concepts: Abstraction, Abstract Classes, Pure Virtual Functions, Encapsulation.

Problem Statement
Create an ATM system using abstraction.

Requirements
1. Create an abstract class ATM.
2. Declare pure virtual functions checkBalance(), withdraw(), and deposit().
3. Create a derived class BankATM.
4. Implement all pure virtual functions.
5. Maintain account balance as private data.
6. Prevent invalid withdrawal and deposit operations.
7. Interact with the ATM using a base-class pointer.
*/

#include <iostream>

class ATM {
  public:
    // Pure virtual functions
    virtual void checkBalance() = 0;
    virtual void withdraw(double amount) = 0;
    virtual void deposit(double amount) = 0;

    // Virtual destructor
    virtual ~ATM() = default;
};

class BankATM : public ATM {
  private:
    double balance;

  public:
    // Parameterized constructor
    BankATM(double amount) : balance(amount) {}

    // Check balance
    void checkBalance() override {
        std::cout << "Available Balance: Rs. " << balance << std::endl;
    }

    // Withdraw amount
    void withdraw(double amount) override {
        if (amount <= 0) {
            std::cout << "Invalid withdrawal amount." << std::endl;
        }
        else if (amount > balance) {
            std::cout << "Insufficient balance." << std::endl;
        }
        else {
            balance -= amount;
            std::cout << "Withdrawal successful." << std::endl;
        }
    }

    // Deposit amount
    void deposit(double amount) override {
        if (amount <= 0) {
            std::cout << "Invalid deposit amount." << std::endl;
        }
        else {
            balance += amount;
            std::cout << "Deposit successful." << std::endl;
        }
    }
};

int main() {
    // Base-class pointer
    ATM* atm = new BankATM(10000);

    // Check initial balance
    atm->checkBalance();

    // Deposit money
    atm->deposit(5000);
    atm->checkBalance();

    // Withdraw money
    atm->withdraw(3000);
    atm->checkBalance();

    // Invalid withdrawal
    atm->withdraw(20000);

    // Invalid deposit
    atm->deposit(-500);

    // Release memory
    delete atm;

    return 0;
}
/*
Expected Output:
Available Balance: Rs. 10000
Deposit successful.
Available Balance: Rs. 15000
Withdrawal successful.
Available Balance: Rs. 12000
Insufficient balance.
Invalid deposit amount.
*/