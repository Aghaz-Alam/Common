/*
Problem 3: Constructor and Destructor — Resource Lifecycle
File: 03_Constructor_Destructor_Lifecycle.cpp

Concepts: Constructors, Destructors, Object Lifecycle, Scope, Stack Unwinding.

Problem Statement
Create a class named Resource that demonstrates object creation and destruction.

Requirements
1. Implement a constructor that displays a resource creation message.
2. Implement a destructor that displays a resource destruction message.
3. Create objects inside main().
4. Create additional objects inside a separate function.
5. Demonstrate the order in which constructors and destructors are called.
6. Demonstrate how object destruction happens when a function scope ends.


Important concepts demonstrated
1. Encapsulation: employeeId, name and salary are private. They cannot be accessed directly from main().
2. Default constructor: Employee() initializes an employee object with default values.
3. Parameterized constructor: Employee(int id, string empName, double empSalary) initializes each employee with the supplied information.
4. Multiple objects: emp1, emp2, emp3 and emp4 are independent objects. Each maintains its own employee ID, name and salary.
5. Member functions: displayDetails() displays employee information, while calculateAnnualSalary() calculates the annual salary.
Remember: Each object has its own copy of non-static data members. Changing one employee object's data does not automatically change another employee object's data.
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