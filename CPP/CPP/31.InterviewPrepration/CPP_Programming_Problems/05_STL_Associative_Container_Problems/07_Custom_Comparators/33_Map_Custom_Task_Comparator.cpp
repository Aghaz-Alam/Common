/*
Problem 33: Priority-Based Task Scheduling
File: 33_Map_Custom_Task_Comparator.cpp

Concepts: Custom Comparator, std::map, Priority Ordering, User-Defined Keys.

Problem Statement
Create a task scheduling system that stores tasks according to their priority.

Requirements
1. Create a Task structure containing priority, task ID, and description.
2. Use a custom comparator to sort tasks by priority.
3. Sort higher-priority tasks before lower-priority tasks.
4. If priorities are equal, sort by task ID.
5. Insert multiple tasks.
6. Display tasks in execution order.
*/

#include <iostream>
#include <map>
#include <string>

using namespace std;

// Structure representing a task
struct Task
{
    int priority;
    int taskId;
    string description;

    Task(int p, int id, string desc)
        : priority(p), taskId(id), description(desc)
    {
    }
};

// Custom comparator
struct TaskComparator
{
    bool operator()(const Task& a, const Task& b) const
    {
        // Higher priority comes first
        if (a.priority != b.priority)
        {
            return a.priority > b.priority;
        }

        // If priority is equal, smaller task ID comes first
        return a.taskId < b.taskId;
    }
};

int main()
{
    // Map stores Task objects as keys
    // Custom comparator determines their ordering
    map<Task, string, TaskComparator> taskSchedule;

    // Insert tasks
    taskSchedule.insert({
        Task(3, 105, "Generate diagnostic report"), "Pending"
    });

    taskSchedule.insert({
        Task(5, 101, "Handle critical system failure"), "Pending"
    });

    taskSchedule.insert({
        Task(2, 103, "Update software documentation"), "Pending"
    });

    taskSchedule.insert({
        Task(5, 102, "Restart communication service"), "Pending"
    });

    taskSchedule.insert({
        Task(4, 104, "Check sensor readings"), "Pending"
    });

    taskSchedule.insert({
        Task(3, 106, "Perform system health check"), "Pending"
    });

    // Display tasks in execution order
    cout << "TASK EXECUTION ORDER\n";
    cout << "--------------------\n";

    for (const auto& entry : taskSchedule)
    {
        cout << "Priority: " << entry.first.priority
             << " | Task ID: " << entry.first.taskId
             << " | Description: " << entry.first.description
             << " | Status: " << entry.second << endl;
    }

    cout << "\nTotal tasks: " << taskSchedule.size() << endl;

    return 0;
}
/*
Expected Output
TASK EXECUTION ORDER
--------------------
Priority: 5 | Task ID: 101 | Description: Handle critical system failure | Status: Pending
Priority: 5 | Task ID: 102 | Description: Restart communication service | Status: Pending
Priority: 4 | Task ID: 104 | Description: Check sensor readings | Status: Pending
Priority: 3 | Task ID: 105 | Description: Generate diagnostic report | Status: Pending
Priority: 3 | Task ID: 106 | Description: Perform system health check | Status: Pending
Priority: 2 | Task ID: 103 | Description: Update software documentation | Status: Pending

Total tasks: 6

----------------------------------
Understand the Concepts
A. Why are we using std::map?
Normally, std::map stores data in key-value pairs.
map<int, string> employees;

employees.insert({101, "Rahul"});
employees.insert({102, "Amit"});

Here:
- int is the key.
- string is the value.
In this problem, we want to use an entire Task object as the key.
map<Task, string, TaskComparator> taskSchedule;

Here:
Part	Meaning
Task	Key type
string	Value type (task status)
TaskComparator	Custom sorting rule

The map stores each task as a key and its status as the associated value.

----------------------------------
B. Understanding the Task structure
struct Task
{
    int priority;
    int taskId;
    string description;
};

Each task contains three pieces of information:
- priority: Determines the importance of the task.
- taskId: Uniquely identifies the task in our example.
- description: Explains what the task needs to do.

For example:
Task(5, 101, "Handle critical system failure");

This creates a task with:
- Priority = 5
- Task ID = 101
- Description = Handle critical system failure
The constructor initializes these members:
Task(int p, int id, string desc): priority(p), taskId(id), description(desc)
{
}

This is called a member initializer list.

----------------------------------
C. Understanding the custom comparator
This is the most important part of the problem.
struct TaskComparator
{
    bool operator()(const Task& a, const Task& b) const
    {
        if (a.priority != b.priority)
        {
            return a.priority > b.priority;
        }

        return a.taskId < b.taskId;
    }
};

The comparator decides which task should appear before another task.

First condition: Compare priority
if (a.priority != b.priority)
{
    return a.priority > b.priority;
}

Suppose:
Task A: Priority 5
Task B: Priority 3

The comparison becomes:
5 > 3

Result: true.

This tells the map that Task A should come before Task B.
Therefore, higher-priority tasks appear first.

Second condition: Compare task ID
return a.taskId < b.taskId;

This condition executes only when both tasks have the same priority.

For example:
Task A: Priority 5, ID 101
Task B: Priority 5, ID 102

Priority is equal, so compare IDs:
101 < 102

Result: true.

Therefore, Task ID 101 appears before Task ID 102.

----------------------------------
D. Why do we use operator()?
bool operator()(const Task& a, const Task& b) const

This is called an overloaded function-call operator.
It allows an object of TaskComparator to be called like a function.

For example:
TaskComparator compare;

Task first(5, 101, "Critical task");
Task second(3, 102, "Normal task");

cout << compare(first, second);

Output:
1

The result is 1 because the first task should appear before the second task.
The map automatically calls this comparator when it needs to determine the ordering of its keys.

----------------------------------
E. Understanding the insertion
taskSchedule.insert({Task(5, 101, "Handle critical system failure"), "Pending"});

This inserts a key-value pair:
- Key: Task object.
- Value: "Pending".

The map uses TaskComparator to decide where the task belongs.
You don't need to manually sort the tasks. 
The map maintains its ordering whenever elements are inserted.

----------------------------------
F. Understanding the display
for (const auto& entry : taskSchedule){
    cout << entry.first.priority;
    cout << entry.first.taskId;
    cout << entry.first.description;
    cout << entry.second;
}

Each entry represents one key-value pair.
Expression	                Meaning
entry.first	                Task object (key)
entry.first.priority	    Task priority
entry.first.taskId	        Task ID
entry.first.description	    Task description
entry.second	            Task status

The const auto& avoids copying each map entry and prevents modifying the stored entry 
through this loop.


----------------------------------
4. How the sorting works
Sorting rules
Higher priority first               Rule 1
5 → 4 → 3 → 2

Same priority: smaller ID first     Rule 2
101 → 102
For tasks with equal priority 5.

The final ordering is:
Priority	  Task ID	Description
5	          101	    Handle critical system failure
5	          102	    Restart communication service
4	          104	    Check sensor readings
3	          105	    Generate diagnostic report
3	          106	    Perform system health check
2	          103	    Update software documentation

----------------------------------
Q1. Why do we use a custom comparator?
Because the default ordering may not match our requirements. 
Here, we need descending priority followed by ascending task ID.


Q2. Does std::map automatically sort elements?
Yes. It maintains keys in sorted order according to its comparator.


Q3. Can we use a structure as a map key?
Yes. We must provide an appropriate comparison rule, such as a custom comparator.


Q4. What happens if two tasks have the same priority and task ID?
The comparator considers them equivalent. 
The std::map will not insert the second task, even if their descriptions differ.


Q5. What does the comparator return?
It returns true when the first argument should appear before the second argument. 
Otherwise, it returns false.


Q6. What is the time complexity?
For n tasks:
- Insertion: O(log n) per task.
- Searching: O(log n).
- Deletion: O(log n).
- Displaying all tasks: O(n).
Inserting all tasks takes O(n log n).


One important design note: This solution uses std::map<Task, string, 
TaskComparator> because the task object itself is the key. 

The comparator uses priority and task ID to establish ordering and uniqueness. 
If you wanted to use task ID as the key and store the task as the value, 
you could instead use std::map<int, Task>, but that would require a different 
approach to priority ordering.
*/
