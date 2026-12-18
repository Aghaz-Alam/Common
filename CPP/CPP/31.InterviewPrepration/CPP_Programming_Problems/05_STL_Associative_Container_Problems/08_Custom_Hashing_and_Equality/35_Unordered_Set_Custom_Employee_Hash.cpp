/*
Problem 35: Custom Hashing — Employee ID
File: 35_Unordered_Set_Custom_Employee_Hash.cpp

Concepts: Custom Hash Function, Custom Equality, unordered_set.

Problem Statement
Create an employee registration system using custom hashing.

Requirements
1. Create an Employee structure containing employee ID and name.
2. Store employee objects inside an unordered_set.
3. Implement a custom hash function using employee ID.
4. Implement equality based on employee ID.
5. Reject duplicate employee IDs.
6. Search for an employee using employee ID.
7. Demonstrate how custom hashing supports user-defined types.
*/

#include <iostream>
#include <string>
#include <unordered_set>

using namespace std;

// Employee structure
struct Employee
{
    int employeeId;
    string name;

    Employee(int id, string employeeName)
        : employeeId(id), name(employeeName)
    {
    }
};

// Custom hash function
struct EmployeeHash
{
    size_t operator()(const Employee& employee) const
    {
        return hash<int>()(employee.employeeId);
    }
};

// Custom equality function
struct EmployeeEqual
{
    bool operator()(const Employee& e1, const Employee& e2) const
    {
        return e1.employeeId == e2.employeeId;
    }
};

int main()
{
    // Store Employee objects inside unordered_set
    unordered_set<Employee, EmployeeHash, EmployeeEqual> employees;

    // Register employees
    auto result1 = employees.insert(Employee(101, "Rahul"));
    auto result2 = employees.insert(Employee(102, "Amit"));
    auto result3 = employees.insert(Employee(103, "Priya"));
    auto result4 = employees.insert(Employee(104, "Sneha"));

    cout << "EMPLOYEE REGISTRATION\n";
    cout << "---------------------\n";

    cout << "Employee 101: "
         << (result1.second ? "Registered" : "Already Exists") << endl;

    cout << "Employee 102: "
         << (result2.second ? "Registered" : "Already Exists") << endl;

    cout << "Employee 103: "
         << (result3.second ? "Registered" : "Already Exists") << endl;

    cout << "Employee 104: "
         << (result4.second ? "Registered" : "Already Exists") << endl;

    // Attempt to register a duplicate employee ID
    auto duplicateResult = employees.insert(Employee(102, "Another Name"));

    if (duplicateResult.second)
    {
        cout << "\nEmployee registered successfully.\n";
    }
    else
    {
        cout << "\nDuplicate employee ID: 102. Registration rejected.\n";
    }

    // Display all registered employees
    cout << "\nREGISTERED EMPLOYEES\n";
    cout << "--------------------\n";

    for (const auto& employee : employees)
    {
        cout << "Employee ID: " << employee.employeeId
             << " | Name: " << employee.name << endl;
    }

    // Search for an employee using employee ID
    int searchId = 103;

    Employee searchEmployee(searchId, "");

    auto it = employees.find(searchEmployee);

    cout << "\nEMPLOYEE SEARCH\n";
    cout << "---------------\n";

    if (it != employees.end())
    {
        cout << "Employee found!\n";
        cout << "Employee ID: " << it->employeeId << endl;
        cout << "Name: " << it->name << endl;
    }
    else
    {
        cout << "Employee with ID " << searchId << " not found.\n";
    }

    // Search for an employee who does not exist
    int missingId = 105;

    Employee missingEmployee(missingId, "");

    auto it2 = employees.find(missingEmployee);

    if (it2 == employees.end())
    {
        cout << "\nEmployee with ID "
             << missingId << " not found.\n";
    }

    cout << "\nTotal registered employees: "
         << employees.size() << endl;

    return 0;
}
/*
Expected Output
The order of elements in an unordered_set is unspecified. The employee display order may vary.
EMPLOYEE REGISTRATION
---------------------
Employee 101: Registered
Employee 102: Registered
Employee 103: Registered
Employee 104: Registered

Duplicate employee ID: 102. Registration rejected.

REGISTERED EMPLOYEES
--------------------
Employee ID: 104 | Name: Sneha
Employee ID: 103 | Name: Priya
Employee ID: 102 | Name: Amit
Employee ID: 101 | Name: Rahul

EMPLOYEE SEARCH
---------------
Employee found!
Employee ID: 103
Name: Priya

Employee with ID 105 not found.
Total registered employees: 4

------------------------------------
Understand the Concepts
A. What is the purpose of this program?
In the previous problem, we used unordered_map to store student objects as keys and 
marks as values.

In this problem, we use unordered_set to store employee objects directly.
Compare:
// Previous problem
unordered_map<Student, int, StudentHash, StudentEqual> students;

// Current problem
unordered_set<Employee, EmployeeHash, EmployeeEqual> employees;

The difference:
Container	    Stores
unordered_map	Key-value pairs
unordered_set	Unique elements

Here, we only need to maintain a collection of unique employees. 
We don't need a separate mapped value.

------------------------------------
B. Understanding the Employee structure
struct Employee
{
    int employeeId;
    string name;

    Employee(int id, string employeeName) : employeeId(id), name(employeeName)
    {
    }
};

Each employee contains:
- employeeId: Unique employee identification number.
- name: Employee name.
Example:
Employee e1(101, "Rahul");

This creates an employee object with ID 101 and name "Rahul".


------------------------------------
C. Understanding the custom hash function
struct EmployeeHash
{
    size_t operator()(const Employee& employee) const
    {
        return hash<int>()(employee.employeeId);
    }
};

The purpose of this function is to calculate a hash value using the employee ID.

Let's understand the important parts.
1. size_t

The return type of the hash function.
It is an unsigned integer type commonly used for sizes and hash values.

2. operator()
size_t operator()(const Employee& employee) const

This is an overloaded function-call operator.
It allows us to call an object like a function.

Example:
EmployeeHash hashFunction;
Employee e1(101, "Rahul");
size_t hashValue = hashFunction(e1);


3. hash<int>()
return hash<int>()(employee.employeeId);

std::hash<int> is the standard library hash function for integer values.
We use it to generate a hash value from the employee ID.

Conceptually:
Custom hashing process
                            Employee object
                                ID: 101
                               Name: Rahul
                                    |
                                    v
                              EmployeeHash
                             hash<int>()(101)
                                    |
                                    v
                                Hash value
                    Used by unordered_set for bucket selection

----------------------------------------
D. Understanding the custom equality function
struct EmployeeEqual
{
    bool operator()(const Employee& e1, const Employee& e2) const
    {
        return e1.employeeId == e2.employeeId;
    }
};

This function determines whether two employee objects represent the same employee.

We compare only the employee IDs.
Example:
Employee e1(102, "Amit");
Employee e2(102, "Another Name");

Comparison:
e1.employeeId == e2.employeeId

Result:
102 == 102
true

Therefore, these two objects are considered equal, even though their names are different.

Why compare only employee ID?
Because the employee ID is the unique identifier in our registration system. 
An employee cannot register twice using the same ID.

----------------------------------------
E. Why do we need both hash and equality functions?
Both functions have different responsibilities.
Function	    Responsibility
EmployeeHash	Calculates the hash value and helps select a bucket
EmployeeEqual	Checks whether two employee objects are equal

An important rule:
If two employee objects are equal, they must produce the same hash value.

For example:
Employee e1(102, "Amit");
Employee e2(102, "Another Name");


Both have ID 102.

Therefore:
- Equality returns true.
- Both produce the same hash value.
Two unequal employees may still have the same hash value. 
This is called a hash collision. The equality function distinguishes them.


----------------------------------------
F. Understanding the unordered_set declaration
unordered_set<Employee, EmployeeHash, EmployeeEqual> employees;

There are three template parameters:
Parameter	    Meaning
Employee	    Element type
EmployeeHash	Custom hash function
EmployeeEqual	Custom equality function

The container uses these functions whenever it needs to insert, search for, 
or identify equivalent employee objects.

----------------------------------------
G. Understanding insertion and duplicate rejection
auto result1 = employees.insert(Employee(101, "Rahul"));

This inserts an employee object into the set.

The insert() function returns a pair:
- result.first: Iterator pointing to the inserted element or existing equivalent element.
- result.second: true if insertion succeeded; false if an equivalent element already exists.

Now consider:
auto duplicateResult = employees.insert(Employee(102, "Another Name"));

An employee with ID 102 already exists.

The equality function compares:
102 == 102

It returns true, so the second employee is rejected.

The original employee record remains:
Employee ID: 102
Name: Amit

The name "Another Name" is not stored.

----------------------------------------
H. Understanding employee search
int searchId = 103;
Employee searchEmployee(searchId, "");
auto it = employees.find(searchEmployee);

Here, we create a temporary search object:
Employee(103, "")

The name is empty because our equality function compares only employee IDs.

The container:
1. Calculates the hash using employee ID 103.
2. Selects the corresponding bucket.
3. Uses the equality function to identify a matching employee.
4. Returns an iterator to the matching employee, if found.

Check the result:
if (it != employees.end())

If the iterator is not equal to end(), the employee exists.

Access its members:
it->employeeId
it->name

----------------------------------------
I. Why can't we directly search using an integer ID?
You might wonder why we need to create this object:
Employee searchEmployee(103, "");

Why can't we simply write:
employees.find(103);

Because the set stores Employee objects, not integers.
Its key/element type is Employee. The find() operation expects a compatible key type.
For this implementation, creating a temporary Employee object is a straightforward way 
to search using an ID.

----------------------------------------
Q1. Why use unordered_set instead of unordered_map?
We only need to store unique employee objects. 
There is no separate value associated with each employee, so unordered_set is appropriate.

----------------------------------------
Q2. How does unordered_set reject duplicate employees?
It uses the hash function to select a bucket and the equality function to check 
whether an equivalent element already exists.

----------------------------------------
Q3. What happens if two employees have the same ID but different names?
The equality function considers them equal because it compares only employee IDs. 
The second insertion is rejected.

----------------------------------------
Q4. Can two different employee IDs generate the same hash value?
Yes. This is called a hash collision. 
The equality function distinguishes the employees.

----------------------------------------
Q5. Does unordered_set maintain insertion order?
No. Its iteration order is unspecified.

----------------------------------------
Q6. What is the average time complexity of insertion and searching?
Both are O(1) on average and O(n) in the worst case.

----------------------------------------
Q7. Can we modify an employee ID after inserting the object?
Not directly through an unordered_set iterator. 
Its elements are treated as constant to protect the container's hashing and equality requirements. 
To change an ID, erase the old object and insert a new one.

----------------------------------------
Q8. Can we compare both employee ID and name?
Yes. But if employee ID alone defines uniqueness, comparing the name as well would 
change the identity rule. 
The hash and equality functions must always be consistent.

----------------------------------------
5. Time Complexity
Let n represent the number of employees.
Operation	            Average case	Worst case
Insert	                O(1)	        O(n)
Search (find)	        O(1)	        O(n)
Delete	                O(1)	        O(n)
Display all employees	O(n)	        O(n)

Key takeaway: 
In Problem 34, we used a custom key with unordered_map and stored marks as mapped values. 
In Problem 35, we used a custom element with unordered_set and stored only unique employee objects. 
Both require a compatible custom hash function and equality function.
*/