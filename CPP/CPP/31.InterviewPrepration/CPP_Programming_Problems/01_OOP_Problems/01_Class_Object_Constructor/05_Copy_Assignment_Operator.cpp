/*
Problem 5: Assignment Operator — Bank Account
File: 05_Copy_Assignment_Operator.cpp

Concepts: Copy Assignment Operator, Object Assignment, Shallow Copy, Deep Copy.

Problem Statement
Create a BankAccount class that demonstrates copy assignment between objects.

Requirements
1. Declare private members accountNumber, accountHolder, and balance.
2. Implement a parameterized constructor.
3. Create two different objects.
4. Assign one object to another using the assignment operator.
5. Display the values before and after assignment.
6. If dynamic memory is used, implement proper deep-copy assignment.
*/


#include <iostream>
#include <string>
using namespace std;

class BankAccount
{
private:
    int accountNumber;
    string accountHolder;
    double* balance;

public:

    // Parameterized Constructor
    BankAccount(int accNo, string holder, double amount)
    {
        accountNumber = accNo;
        accountHolder = holder;

        // Dynamically allocate memory
        balance = new double(amount);
    }

    // Copy Assignment Operator - Deep Copy
    BankAccount& operator=(const BankAccount& other)
    {
        cout << "Copy Assignment Operator Called" << endl;

        // Check for self-assignment
        if (this == &other)
        {
            return *this;
        }

        // Copy normal data members
        accountNumber = other.accountNumber;
        accountHolder = other.accountHolder;

        // Copy dynamically allocated data
        *balance = *other.balance;

        return *this;
    }

    // Function to display account details
    void displayDetails() const
    {
        cout << "Account Number : " << accountNumber << endl;
        cout << "Account Holder : " << accountHolder << endl;
        cout << "Balance        : " << *balance << endl;
    }

    // Function to update balance
    void updateBalance(double amount)
    {
        *balance = amount;
    }

    // Destructor
    ~BankAccount()
    {
        delete balance;
        cout << "Memory released for Account: "
             << accountNumber << endl;
    }
};

int main()
{
    // Creating two different objects
    BankAccount account1(101, "Rahul", 50000);
    BankAccount account2(102, "Priya", 75000);

    cout << "===== Before Assignment =====" << endl;

    cout << "Account 1:" << endl;
    account1.displayDetails();

    cout << "\nAccount 2:" << endl;
    account2.displayDetails();

    // Copy assignment
    account2 = account1;

    cout << "\n===== After Assignment =====" << endl;

    cout << "Account 1:" << endl;
    account1.displayDetails();

    cout << "\nAccount 2:" << endl;
    account2.displayDetails();

    // Modify account2 balance
    account2.updateBalance(90000);

    cout << "\n===== After Modifying Account 2 =====" << endl;

    cout << "Account 1:" << endl;
    account1.displayDetails();

    cout << "\nAccount 2:" << endl;
    account2.displayDetails();

    return 0;
}
/*
Expected Output:
===== Before Assignment =====
Account 1:
Account Number : 101
Account Holder : Rahul
Balance        : 50000

Account 2:
Account Number : 102
Account Holder : Priya
Balance        : 75000
Copy Assignment Operator Called

===== After Assignment =====
Account 1:
Account Number : 101
Account Holder : Rahul
Balance        : 50000

Account 2:
Account Number : 101
Account Holder : Rahul
Balance        : 50000

===== After Modifying Account 2 =====
Account 1:
Account Number : 101
Account Holder : Rahul
Balance        : 50000

Account 2:
Account Number : 101
Account Holder : Rahul
Balance        : 90000
Memory released for Account: 101
Memory released for Account: 101    
*/
