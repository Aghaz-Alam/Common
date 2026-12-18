/*
Problem 29: Employee Sorting by Salary
File: 29_Set_Custom_Employee_Comparator.cpp

Concepts: Custom Comparator, Struct, std::set, User-Defined Types.

Problem Statement
Create an employee management system that stores employee objects in a set sorted by salary.

Requirements
1. Create an Employee structure containing ID, name, and salary.
2. Implement a custom comparator.
3. Sort employees by salary in descending order.
4. If two employees have the same salary, sort by employee ID in ascending order.
5. Insert multiple employee objects.
6. Display employee details in the required order.
*/


/*
Problem 29: Employee Sorting by Salary
File: 29_Set_Custom_Employee_Comparator.cpp

Concepts:
Custom Comparator, Struct, std::set,
User-Defined Types, Multiple Sorting Criteria.

Problem Statement
Create an employee management system that stores employee objects in a set sorted by salary.

Requirements
1. Create an Employee structure containing ID, name, and salary.
2. Implement a custom comparator.
3. Sort employees by salary in descending order.
4. If two employees have the same salary, sort by employee ID in ascending order.
5. Insert multiple employee objects.
6. Display employee details in the required order.
*/

#include <iostream>
#include <set>
#include <string>

// Step 1: Create Employee structure
struct Employee{
    int id;
    std::string name;
    double salary;

    Employee(int employeeId, std::string employeeName, double employeeSalary)
        : id(employeeId), name(employeeName), salary(employeeSalary){
    }
};

// Step 2: Create custom comparator
struct EmployeeComparator{
    bool operator()(const Employee& a, const Employee& b) const{
        // Higher salary comes first
        if (a.salary != b.salary){
            return a.salary > b.salary;
        }

        // If salaries are equal, smaller employee ID comes first
        return a.id < b.id;
    }
};

int main(){
    // Step 3: Create set using custom comparator
    std::set<Employee, EmployeeComparator> employees;

    // Step 4: Insert employee objects
    employees.insert(Employee(105, "Rahul", 75000));
    employees.insert(Employee(102, "Amit", 85000));
    employees.insert(Employee(108, "Priya", 75000));
    employees.insert(Employee(101, "Sneha", 95000));
    employees.insert(Employee(104, "Kiran", 85000));
    employees.insert(Employee(103, "Arjun", 65000));
    employees.insert(Employee(106, "Neha", 95000));

    // Step 5: Display employees in required order
    std::cout << "Employees Sorted by Salary:\n";
    std::cout << "-----------------------------------\n";

    for (auto it = employees.begin(); it != employees.end(); ++it){
      std::cout << "ID: " << it->id << " | Name: " << it->name << " | Salary: " << it->salary << '\n';
    }

    return 0;
}
/*
Expected Output
Employees Sorted by Salary:
-----------------------------------
ID: 101 | Name: Sneha | Salary: 95000
ID: 106 | Name: Neha | Salary: 95000
ID: 102 | Name: Amit | Salary: 85000
ID: 104 | Name: Kiran | Salary: 85000
ID: 105 | Name: Rahul | Salary: 75000
ID: 108 | Name: Priya | Salary: 75000
ID: 103 | Name: Arjun | Salary: 65000


Notice:
- Salary 95000 comes before 85000.
- Employees with salary 95000 are sorted by ID: 101, then 106.
- Employees with salary 85000 are sorted by ID: 102, then 104.

-----------------------------------
A. Creating an Employee structure
struct Employee
{
    int id;
    std::string name;
    double salary;
};

A structure groups multiple related data members into one user-defined type.

Here, each employee has:
Member	    Data type	    Purpose
id	        int	            Employee identification number
name	    std::string	    Employee name
salary	    double	        Employee salary

Instead of maintaining three separate arrays, 
we can create one employee object containing all three values.

For example:
Employee employee;

employee.id = 101;
employee.name = "Sneha";
employee.salary = 95000;


In our complete program, we use a parameterized constructor to initialize all three members.
Employee(int employeeId, std::string employeeName, double employeeSalary)
    : id(employeeId), name(employeeName), salary(employeeSalary){
}

The initializer list initializes the members when the object is created.

-----------------------------
B. Creating a custom comparator
This is the most important part of the problem.
struct EmployeeComparator
{
    bool operator()(const Employee& a, const Employee& b) const
    {
        if (a.salary != b.salary)
        {
            return a.salary > b.salary;
        }

        return a.id < b.id;
    }
};

The comparator defines how two employee objects should be ordered.

We have two conditions.
Condition 1: Sort by salary in descending order
if (a.salary != b.salary){
    return a.salary > b.salary;
}

Example:
Employee A salary = 95000
Employee B salary = 75000


Comparison:
95000 > 75000

Result: true.
Therefore, the employee earning 95000 comes before the employee earning 75000.


Condition 2: If salaries are equal, sort by ID in ascending order
return a.id < b.id;

Example:
Employee A:
ID = 102
Salary = 85000

Employee B:
ID = 104
Salary = 85000


Comparison:
102 < 104

Result: true.

Therefore, employee 102 comes before employee 104.

-----------------------------
C. Why do we use const Employee&?
bool operator()(const Employee& a, const Employee& b) const

Let's understand the three parts:
- const Employee& a: Accepts the first employee without copying it and prevents modification.
- const Employee& b: Accepts the second employee without copying it and prevents modification.
- Final const: Prevents modification of the comparator object's state.
Passing by reference avoids unnecessary copies of employee objects, 
especially when they contain strings.

-----------------------------
D. Creating a set with a custom comparator
std::set<Employee, EmployeeComparator> employees;

Normally, we write:
std::set<int> numbers;

Here, the set knows how to compare integers using its default comparator.
But in our problem, we are storing Employee objects.
The compiler does not automatically know whether employees should be sorted by ID, salary, or name.

Therefore, we provide:
EmployeeComparator

This tells the set to use our custom comparison logic.

-----------------------------
E. How does the set apply both conditions?
Consider these employees:
Employee ID	Name	Salary
105	     Rahul	    75000
102	     Amit	    85000
108	     Priya	    75000
101	     Sneha	    95000
104	     Kiran	    85000
103	     Arjun	    65000
106	     Neha	    95000

The comparator first checks salary.
If salaries are different, higher salary comes first.
If salaries are equal, it compares employee IDs.

The final order is:
Salary: 95000
Highest

- ID 101 — Sneha
- ID 106 — Neha
  
  Salary: 85000
- ID 102 — Amit
- ID 104 — Kiran
  
  Salary: 75000
- ID 105 — Rahul
- ID 108 — Priya
  
  Salary: 65000
- ID 103 — Arjun

-----------------------------
4. Important Concept: Comparator and Duplicate Objects
A std::set does not allow two elements that are equivalent according to its comparator.

In our comparator, two employees are considered equivalent when:
- Their salaries are equal.
- Their IDs are equal.
The employee names are not considered in the comparison.

For example:
Employee(101, "Sneha", 95000);
Employee(101, "AnotherName", 95000);

These two objects are equivalent according to our comparator. 
The second insertion will not be accepted.

However:
Employee(101, "Sneha", 95000);
Employee(102, "Neha", 95000);

Both are accepted because their IDs are different.

Important: The comparator must provide a strict weak ordering. 
Avoid using <= or >= in this comparison logic. Use < and > as appropriate.

-----------------------------
5. Requirement Verification
Requirement	                                        Implementation
1. Employee structure with ID, name and salary	    struct Employee
2. Implement custom comparator	                    struct EmployeeComparator
3. Salary descending order	                        a.salary > b.salary
4. Equal salary sorted by ID ascending	            a.id < b.id
5. Insert multiple employee objects	                employees.insert(Employee(...))
6. Display employee details in required order	    Iterate through employees

All 6 requirements satisfied

-----------------------------
6. Time Complexity
Let n be the number of employees.
Operation	                    Time complexity
Insert one employee	            O(log n)
Insert n employees	            O(n log n)
Display all employees	        O(n)
Compare two employee objects	O(1)

----------------------------

1. Can we store user-defined objects in a set?
Yes. We must provide a suitable comparison rule, either through an overloaded 
comparison operator or a custom comparator.

2. Why do we need a custom comparator here?
Because the requirement specifies two sorting conditions: salary descending and 
employee ID ascending when salaries are equal.

3. What is a function object?
A function object is an object of a class or structure that overloads operator() 
so it can be called like a function.

4. Why do we use const Employee& instead of passing objects by value?
To avoid unnecessary copying and prevent modification of the employee objects.

5. What happens if two employees have the same salary and ID?
The comparator considers them equivalent, so the set does not insert the second 
equivalent employee.

6. Can we sort by three conditions?
Yes. We can add more comparison conditions. For example:
1. Salary descending.
2. Employee ID ascending.
3. Employee name alphabetically.
7. What is the difference between set and multiset for employee objects?
- set stores only one element from each comparator-equivalence group.
- multiset allows multiple elements from the same comparator-equivalence group.

Important learning point: Problem 28 used a custom comparator for primitive integers. 
Problem 29 extends that concept to user-defined objects and multiple sorting conditions. 
This is a common interview pattern when sorting employees, products, students, or 
other real-world records.
*/