/*
Problem 34: Custom Hashing — Student Records
File: 34_Unordered_Map_Custom_Student_Hash.cpp

Concepts: Custom Hashing, Custom Equality, unordered_map, User-Defined Types.

Problem Statement
Create a student record management system using a custom key type in std::unordered_map.

Requirements
1. Create a Student structure containing roll number and name.
2. Use the student object as the map key.
3. Implement a custom hash function.
4. Implement a custom equality function.
5. Store student marks as mapped values.
6. Search for student records using student keys.
7. Demonstrate insertion and lookup.
*/


#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

// Student structure
struct Student
{
    int rollNumber;
    string name;

    Student(int roll, string studentName)
        : rollNumber(roll), name(studentName)
    {
    }
};

// Custom hash function
struct StudentHash
{
    size_t operator()(const Student& student) const
    {
        return hash<int>()(student.rollNumber);
    }
};

// Custom equality function
struct StudentEqual
{
    bool operator()(const Student& s1, const Student& s2) const
    {
        return s1.rollNumber == s2.rollNumber;
    }
};

int main()
{
    // Student object is the key and marks are the mapped values
    unordered_map<Student, int, StudentHash, StudentEqual> studentRecords;

    // Insert student records
    studentRecords.insert({
        Student(101, "Rahul"), 85
    });

    studentRecords.insert({
        Student(102, "Amit"), 92
    });

    studentRecords.insert({
        Student(103, "Priya"), 78
    });

    studentRecords.insert({
        Student(104, "Sneha"), 88
    });

    // Display all student records
    cout << "STUDENT RECORDS\n";
    cout << "---------------\n";

    for (const auto& entry : studentRecords)
    {
        cout << "Roll Number: " << entry.first.rollNumber
             << " | Name: " << entry.first.name
             << " | Marks: " << entry.second << endl;
    }

    // Search for a student using a student key
    Student searchStudent(102, "Amit");

    auto it = studentRecords.find(searchStudent);

    cout << "\nSEARCH RESULT\n";
    cout << "-------------\n";

    if (it != studentRecords.end())
    {
        cout << "Student found!\n";
        cout << "Roll Number: " << it->first.rollNumber << endl;
        cout << "Name: " << it->first.name << endl;
        cout << "Marks: " << it->second << endl;
    }
    else
    {
        cout << "Student not found!\n";
    }

    // Search for a student who does not exist
    Student missingStudent(105, "Kiran");

    auto it2 = studentRecords.find(missingStudent);

    if (it2 == studentRecords.end())
    {
        cout << "\nStudent with Roll Number "
             << missingStudent.rollNumber
             << " not found!\n";
    }

    // Demonstrate duplicate insertion
    auto result = studentRecords.insert({
        Student(102, "Another Name"), 95
    });

    if (result.second)
    {
        cout << "\nStudent inserted successfully.\n";
    }
    else
    {
        cout << "\nDuplicate student roll number. Insertion rejected.\n";
    }

    cout << "\nTotal students: " << studentRecords.size() << endl;

    return 0;
}
/*
Expected Output
The iteration order of unordered_map is unspecified, so the student display order may vary. 
One possible output is:

STUDENT RECORDS
---------------
Roll Number: 104 | Name: Sneha | Marks: 88
Roll Number: 103 | Name: Priya | Marks: 78
Roll Number: 102 | Name: Amit | Marks: 92
Roll Number: 101 | Name: Rahul | Marks: 85

SEARCH RESULT
-------------
Student found!
Roll Number: 102
Name: Amit
Marks: 92

Student with Roll Number 105 not found!
Duplicate student roll number. Insertion rejected.
Total students: 4

---------------------------------------
Understand the Concepts
A. What is the purpose of this program?
Normally, we use simple data types as keys in an unordered_map.
unordered_map<int, string> students;

Here, an integer is the key and a string is the value.

But this problem requires a complete Student object as the key.
unordered_map<Student, int, StudentHash, StudentEqual> studentRecords;

We want the following relationship:
Student key	                Mapped value
"Student(101, ""Rahul"")"	85
"Student(102, ""Amit"")"	92
"Student(103, ""Priya"")"	78
"Student(104, ""Sneha"")"	88

The key is a user-defined type, so we need to tell unordered_map two things:
1. How to calculate a hash value for a student.
2. How to check whether two student keys are equal.
That's why we implement custom hashing and custom equality.

---------------------------------------
B. Understanding the Student structure
struct Student
{
    int rollNumber;
    string name;

    Student(int roll, string studentName) : rollNumber(roll), name(studentName)
    {
    }
};

This structure contains two data members:
- rollNumber: Identifies the student.
- name: Stores the student's name.

Example:
Student s1(101, "Rahul");

This creates a student object with roll number 101 and name "Rahul".

---------------------------------------
C. What is hashing?
Hashing is the process of converting a key into a numeric hash value.
unordered_map uses this hash value to decide which bucket should hold the key.

For example:
Student s1(101, "Rahul");

Our custom hash function uses the roll number to calculate the hash.

Conceptually:
Student object
      |
      v
Roll number = 101
      |
      v
Custom hash function
      |
      v
Hash value
      |
      v
Bucket selection

The hash value is not necessarily the bucket number itself. 
The container uses it to determine the appropriate bucket.

---------------------------------------
D. Understanding the custom hash function
struct StudentHash
{
    size_t operator()(const Student& student) const
    {
        return hash<int>()(student.rollNumber);
    }
};

Let's understand each part.
1. size_t
size_t

It is an unsigned integer type commonly used for sizes and hash values.
A hash function returns a numeric value, so size_t is the expected return type.


2. operator()
size_t operator()(const Student& student) const
This overloads the function-call operator.

It allows the hash object to be called like a normal function:
StudentHash hashFunction;

Student s1(101, "Rahul");
size_t hashValue = hashFunction(s1);


3. const Student& student
The function receives a reference to the student object.
- const: The function cannot modify the student.
- &: The object is not copied.


4. hash<int>()
return hash<int>()(student.rollNumber);

std::hash<int> is the standard library's hash function for integers.
Here, we are applying it to the student's roll number.
For this example, the hash function uses only the roll number, not the name.


---------------------------------------
E. Understanding the custom equality function
struct StudentEqual
{
    bool operator()(const Student& s1, const Student& s2) const
    {
        return s1.rollNumber == s2.rollNumber;
    }
};

The equality function checks whether two student objects represent the same student.
In our program, two student objects are considered equal when their roll numbers match.

Example:
Student s1(102, "Amit");
Student s2(102, "Another Name");

The equality comparison is:
s1.rollNumber == s2.rollNumber

Result:
102 == 102
true

Therefore, both objects are considered equal, even though their names differ.

Why compare only roll number?
Because we are treating roll number as the unique student identifier.

If your application considers both roll number and name necessary for identity, 
the equality function and hash function must both be changed consistently.

---------------------------------------
F. Why must hash and equality work together?
This is an important interview concept.

The following rule must always be satisfied:
If two keys are equal according to the equality function, they must produce the same hash value.

In our example:
Student s1(102, "Amit");
Student s2(102, "Another Name");

Both have roll number 102.

Therefore:
- Equality result: true.
- Hash values: equal, because both hash the same roll number.

This is essential for correct unordered_map behavior.
The reverse is not required: two unequal keys can have the same hash value. 
This is called a hash collision. 
The equality function helps the container distinguish those keys.

---------------------------------------
G. Understanding the unordered_map declaration
unordered_map<Student, int, StudentHash, StudentEqual> studentRecords;

There are four template parameters:
Parameter	                Meaning
Student	                    Key type
int	                        Mapped value type (marks)
StudentHash	                Custom hash function
StudentEqual	            Custom equality function

Compare this with the ordinary declaration:
unordered_map<int, string> data;

The default hash and equality functions work for standard supported key types 
such as int and string.
For our custom Student type, we provide the hash and equality functions explicitly.

---------------------------------------
H. How insertion works
studentRecords.insert({Student(101, "Rahul"), 85});

This inserts one key-value pair:
- Key: Student(101, "Rahul")
- Value: 85

The container internally:
1. Calculates the student's hash.
2. Selects the appropriate bucket.
3. Checks equality against keys in that bucket if necessary.
4. Inserts the record if an equivalent key does not already exist.
I. How searching works
   Student searchStudent(102, "Amit");
   auto it = studentRecords.find(searchStudent);
We create a new student object to search for.

The container calculates its hash and uses the equality function to check for a matching key.
if (it != studentRecords.end())

If the iterator is not equal to end(), the student was found.

Access the record:
it->first.rollNumber
it->first.name
it->second

Expression	            Meaning
it->first	            Student key
it->first.rollNumber	Student roll number
it->first.name	        Student name
it->second	            Student marks

J. Why is duplicate insertion rejected?
Consider this insertion:
auto result = studentRecords.insert({Student(102, "Another Name"), 95});

The existing record already has roll number 102.
Our equality function compares only roll numbers, so the new key is considered equivalent 
to the existing key.

Therefore, insertion is rejected.
if (result.second)

The insert() function returns a pair:
- result.first: Iterator to the existing or newly inserted element.
- result.second: true if insertion succeeded, false if the key already existed.
The original record remains unchanged, including its marks of 92.

4. Visualize the Hashing Process
Searching for Student(102, "Amit")
                        Student search key
                         Roll Number: 102
                            Name: Amit
                                |
                                v
                            StudentHash
                          hash<int>()(102)
                                |
                                v
                          Bucket selected
                                |
                                v
                            StudentEqual
                    Compare roll numbers: 102 == 102
Student found — Marks: 92

5. Time Complexity
Let n be the number of student records.
Operation	        Average case	        Worst case
Insert	            O(1)	                O(n)
Search (find)	    O(1)	                O(n)
Delete	            O(1)	                O(n)
Display all records	O(n)	                O(n)

The average complexity is O(1) because hashing generally allows direct access to 
the relevant bucket. In the worst case, many keys may collide into the same bucket.

---------------------------------------
6. Important Interview Questions
Q1. Why do we need custom hashing for a user-defined type?
Because unordered_map needs a hash function to determine where to store a key. 
A custom structure does not automatically have a suitable standard hash function.

Q2. Why do we need custom equality?
To tell unordered_map how to determine whether two student keys represent the same student.

Q3. Can two different keys have the same hash value?
Yes. This is called a hash collision. The equality function distinguishes unequal keys.

Q4. What happens if two equal keys produce different hash values?
It violates the requirements of the unordered container's hash and equality functions 
and can cause incorrect lookup behavior.

Q5. Does unordered_map sort student records?
No. It organizes elements using hashing. Iteration order is unspecified.

Q6. Why are we using size_t as the hash function's return type?
It is the standard type used for sizes and hash values in the C++ standard library.

Q7. Can we use both roll number and name in the hash function?
Yes, but the equality function must use compatible identity rules. 
Equal objects must always have equal hash values.

Q8. What happens when we insert the same student roll number with different marks?
With this program's equality rule, the second insertion is rejected. 
The original marks remain unchanged. 
To update the marks, find the existing student and modify its mapped value.

Key takeaway: For unordered_map with a user-defined key, you need two things: 
a hash function to determine the bucket and an equality function to identify matching keys. 

Both must follow the rule that equal keys always produce equal hash values.
*/