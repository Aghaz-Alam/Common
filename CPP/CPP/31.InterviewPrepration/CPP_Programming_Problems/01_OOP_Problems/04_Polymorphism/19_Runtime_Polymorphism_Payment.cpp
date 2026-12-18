/*
Problem 19: Payment Processing System
File: 19_Runtime_Polymorphism_Payment.cpp

Concepts: Runtime Polymorphism, Abstract Classes, Pure Virtual Functions, Function Overriding.

Problem Statement
Create a payment processing system that supports multiple payment methods.

Requirements
1. Create an abstract class Payment.
2. Declare a pure virtual function processPayment().
3. Create derived classes CreditCardPayment, UPIPayment, and NetBankingPayment.
4. Override processPayment() in each derived class.
5. Store different payment objects using base-class pointers.
6. Process payments through the common base-class interface.
7. Display the payment method and transaction status.
*/

#include <iostream>
#include <memory>
#include <vector>

class Payment {
  public:
    // Pure virtual function
    virtual void processPayment() = 0;

    // Virtual destructor
    virtual ~Payment() = default;
};

class CreditCardPayment : public Payment {
  public:
    void processPayment() override {
        std::cout << "Payment Method: Credit Card" << std::endl;
        std::cout << "Transaction Status: Successful" << std::endl;
    }
};

class UPIPayment : public Payment {
  public:
    void processPayment() override {
        std::cout << "Payment Method: UPI" << std::endl;
        std::cout << "Transaction Status: Successful" << std::endl;
    }
};

class NetBankingPayment : public Payment {
  public:
    void processPayment() override {
        std::cout << "Payment Method: Net Banking" << std::endl;
        std::cout << "Transaction Status: Successful" << std::endl;
    }
};

int main() {
    // Base-class pointers using unique_ptr
    std::vector<std::unique_ptr<Payment>> payments;

    // Add different payment objects
    payments.push_back(std::make_unique<CreditCardPayment>());
    payments.push_back(std::make_unique<UPIPayment>());
    payments.push_back(std::make_unique<NetBankingPayment>());

    // Process payments using base-class pointers
    for (const auto& payment : payments) {
        payment->processPayment();
        std::cout << std::endl;
    }

    return 0;
}
/*
Output:
Payment Method: Credit Card
Transaction Status: Successful

Payment Method: UPI
Transaction Status: Successful

Payment Method: Net Banking
Transaction Status: Successful
*/