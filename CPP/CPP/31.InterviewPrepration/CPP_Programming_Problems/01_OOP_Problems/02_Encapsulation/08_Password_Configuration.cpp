/*
Problem 8: Password Configuration System
File: 08_Password_Configuration.cpp

Concepts: Encapsulation, Validation, Private Data, Public Interface.

Problem Statement
Create a PasswordConfig class that validates password configuration settings.

Requirements
1. Declare minimum length, maximum length, and required special-character count as private members.
2. Initialize the configuration using a constructor.
3. Implement setter functions with validation.
4. Ensure minimum length does not exceed maximum length.
5. Implement a function to validate whether a supplied password satisfies the configuration.
6. Display the configuration details.
*/


#include <iostream>
#include <string>
using namespace std;

class Resource
{
private:
    string resourceName;

public:

    // Parameterized Constructor
    Resource(string name)
    {
        resourceName = name;
        cout << "Resource Created: " << resourceName << endl;
    }

    // Destructor
    ~Resource()
    {
        cout << "Resource Destroyed: " << resourceName << endl;
    }

    // Member function
    void display() const
    {
        cout << "Resource Name: " << resourceName << endl;
    }
};

// Separate function to demonstrate local object lifecycle
void createResources()
{
    cout << "\nEntering createResources() function" << endl;

    Resource resource3("Database Connection");
    Resource resource4("Network Connection");

    cout << "\nInside createResources() function" << endl;

    resource3.display();
    resource4.display();

    cout << "\nLeaving createResources() function" << endl;

    // resource4 and resource3 are automatically destroyed here
}

int main()
{
    cout << "Entering main() function" << endl;

    // Creating objects inside main()
    Resource resource1("File Handler");
    Resource resource2("Memory Manager");

    cout << "\nInside main() function" << endl;

    resource1.display();
    resource2.display();

    // Calling another function
    createResources();

    cout << "\nBack inside main() function" << endl;

    resource1.display();
    resource2.display();

    cout << "\nLeaving main() function" << endl;

    // resource2 and resource1 are automatically destroyed here

    return 0;
}
/*
Expected Output:
Entering main() function
Resource Created: File Handler
Resource Created: Memory Manager

Inside main() function
Resource Name: File Handler
Resource Name: Memory Manager

Entering createResources() function
Resource Created: Database Connection
Resource Created: Network Connection

Inside createResources() function
Resource Name: Database Connection
Resource Name: Network Connection

Leaving createResources() function
Resource Destroyed: Network Connection
Resource Destroyed: Database Connection

Back inside main() function
Resource Name: File Handler
Resource Name: Memory Manager

Leaving main() function
Resource Destroyed: Memory Manager
Resource Destroyed: File Handler
*/