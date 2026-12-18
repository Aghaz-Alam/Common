/*
Problem 13: Move Iterator — Transfer Elements
File: 13_Move_Iterator.cpp

Concepts: std::move_iterator, std::make_move_iterator, Move Semantics, Rvalue References.

Problem Statement

Transfer string elements from one vector to another using move iterators.

Requirements
1. Create a vector of strings.
2. Create an empty destination vector.
3. Use std::make_move_iterator() to transfer elements.
4. Display the destination vector.
5. Demonstrate the state of source elements after moving.
6. Explain the difference between std::copy() and moving through move iterators.

Important: After moving from strings, their state is valid but unspecified. 
Do not assume that every source string must be empty.


1. Definition
A std::move_iterator is an iterator adapter that converts normal iterator access into move semantics.
Normally, dereferencing a standard iterator returns an lvalue reference to an element.

However, dereferencing a move iterator returns an rvalue reference, allowing the element's resources 
to be transferred instead of copied when the receiving operation supports moving.

Important points:
- Supports move semantics.
- Returns an rvalue reference when dereferenced.
- Helps avoid unnecessary copying of movable objects.
- Commonly used when transferring elements between containers.
- Does not move elements simply by creating the move iterator.
- The actual move happens when an operation consumes the dereferenced element.

2. Syntax
Using std::move_iterator:
std::move_iterator<IteratorType> it;

Using the helper function:
std::make_move_iterator(iterator);

The helper function creates a move iterator from an existing iterator.
*/

#include <iostream>
#include <vector>
#include <string>
#include <iterator>
#include <algorithm>

using namespace std;

int main(){
    // Step 1: Create source vector
    vector<string> source = {"Apple", "Banana", "Orange", "Mango"};

    // Step 2: Create empty destination vector
    vector<string> destination;

    // Reserve memory for destination elements
    destination.reserve(source.size());

    // Display source before moving
    cout << "Source before moving: ";
    for (const string& value : source)
    {
        cout << "[" << value << "] ";
    }

    // Step 3: Transfer elements using move iterators
    copy(make_move_iterator(source.begin()), make_move_iterator(source.end()), back_inserter(destination));

    // Step 4: Display destination elements
    cout << "\n\nDestination after moving: ";
    for (const string& value : destination)
    {
        cout << "[" << value << "] ";
    }

    // Step 5: Display source elements after moving
    cout << "\n\nSource after moving: ";
    for (const string& value : source)
    {
        cout << "[" << value << "] ";
    }

    cout << "\n\nSource vector size: " << source.size();
    cout << "\nDestination vector size: " << destination.size() << endl;

    return 0;
}
/*
Expected output
A typical output with standard library implementations is:
Source before moving: [Apple] [Banana] [Orange] [Mango]

Destination after moving: [Apple] [Banana] [Orange] [Mango]

Source after moving: [] [] [] []

Source vector size: 4
Destination vector size: 4


Important: The empty strings shown in the source are typical results for std::string, 
but C++ does not guarantee that moved-from strings must be empty.

Their state is valid but unspecified.

--------------------------
Step-by-step explanation
Step 1: Create source vector
vector<string> source = {
    "Apple", "Banana", "Orange", "Mango"
};

We create a vector containing four strings.

Initially:
source = {"Apple", "Banana", "Orange", "Mango"}


Step 2: Create destination vector
vector<string> destination;

We create an empty vector to receive the transferred strings.
Initially:
destination = {}


Step 3: Reserve memory
destination.reserve(source.size());

This reserves enough capacity for four elements.

Why do we use reserve()?
- Avoids repeated reallocations while appending these four elements.
- Does not change the vector's size.
- Does not move elements from the source.
- Improves efficiency when the expected number of elements is known.

After reserve:
destination.size()     = 0
destination.capacity() >= 4


Step 4: Transfer elements using move iterators
copy(make_move_iterator(source.begin()), make_move_iterator(source.end()), back_inserter(destination));

This is the most important statement in the program.

Let's understand each argument.
Argument	                        Purpose
make_move_iterator(source.begin())	Creates a move iterator at the first source element
make_move_iterator(source.end())	Represents the end of the source range
back_inserter(destination)	        Appends elements to the destination vector

How does it work?
Normally, an iterator provides an lvalue reference when dereferenced.

For example:
string& value = *source.begin();

But a move iterator provides an rvalue reference:
string&& value = *make_move_iterator(source.begin());

This allows the receiving operation to use the move constructor of std::string.

Conceptually, the operation behaves like:
destination.push_back(std::move(source[0]));
destination.push_back(std::move(source[1]));
destination.push_back(std::move(source[2]));
destination.push_back(std::move(source[3]));


The strings' resources can be transferred to the destination instead of copying their contents.

Step 5: Display destination vector
for (const string& value : destination)
{
    cout << "[" << value << "] ";
}

The destination receives the original string values.
Apple Banana Orange Mango

Step 6: Display source vector after moving
for (const string& value : source)
{
    cout << "[" << value << "] ";
}

The source vector still contains four string objects.
However, each string is in a valid but unspecified state after being moved from.
For std::string, empty strings are a common result.
Important distinction:
source.size()

Still returns 4.
Moving elements does not automatically remove the elements from the source vector.



6. Difference between std::copy() and move iterators
This is the most important interview concept in this problem.

Let's understand using two separate scenarios.
Scenario A: Using normal std::copy()
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
int main(){
    vector<string> source = {"Apple", "Banana", "Orange"};
    vector<string> destination;
    destination.reserve(source.size());

    // Copy elements
    copy(source.begin(), source.end(), back_inserter(destination));

    cout << "Source: ";
    for (const string& value : source)
    {
        cout << value << " ";
    }

    cout << "\nDestination: ";
    for (const string& value : destination)
    {
        cout << value << " ";
    }

    return 0;
}

Output:
Source: Apple Banana Orange
Destination: Apple Banana Orange


What happens?
- Original strings are copied into destination.
- Source elements remain unchanged.
- Both vectors contain their own string values.
Copy operation
Source
Apple | Banana | Orange

Copy

Destination
Apple | Banana | Orange

Source remains unchanged.

Scenario B: Using move iterators
#include <iostream>
#include <vector>
#include <string>
#include <iterator>
#include <algorithm>

using namespace std;
int main(){
    vector<string> source = {"Apple", "Banana", "Orange"};
    vector<string> destination;
    destination.reserve(source.size());

    // Move elements
    copy(make_move_iterator(source.begin()), make_move_iterator(source.end()), back_inserter(destination));

    cout << "Source: ";
    for (const string& value : source)
    {
        cout << "[" << value << "] ";
    }

    cout << "\nDestination: ";
    for (const string& value : destination)
    {
        cout << value << " ";
    }

    return 0;
}


Typical output:
Source: [] [] []
Destination: Apple Banana Orange

Again, the source strings are valid but their exact values are unspecified.
*/