/*
Problem 37: Custom Hashing — Coordinate System
File: 37_Unordered_Set_Custom_Coordinate_Hash.cpp

Concepts: Custom Hashing, Custom Equality, User-Defined Types, unordered_set.

Problem Statement
Create a coordinate management system using std::unordered_set.

Requirements
1. Create a Coordinate structure containing X and Y values.
2. Store coordinate objects in an unordered set.
3. Implement a hash function using both X and Y.
4. Implement equality by comparing both coordinates.
5. Prevent duplicate coordinates.
6. Search for a specific coordinate.
7. Display all unique coordinates.
*/

#include <iostream>
#include <unordered_set>

using namespace std;

// Coordinate structure
struct Coordinate
{
    int x;
    int y;

    Coordinate(int xValue, int yValue)
        : x(xValue), y(yValue)
    {
    }
};

// Custom hash function
struct CoordinateHash
{
    size_t operator()(const Coordinate& coordinate) const
    {
        size_t hashX = hash<int>()(coordinate.x);
        size_t hashY = hash<int>()(coordinate.y);

        // Combine the hash values of X and Y
        return hashX ^ (hashY << 1);
    }
};

// Custom equality function
struct CoordinateEqual
{
    bool operator()(const Coordinate& c1,
                    const Coordinate& c2) const
    {
        return c1.x == c2.x && c1.y == c2.y;
    }
};

int main()
{
    // Store unique coordinates
    unordered_set<Coordinate, CoordinateHash, CoordinateEqual> coordinates;

    // Insert coordinates
    coordinates.insert(Coordinate(10, 20));
    coordinates.insert(Coordinate(30, 40));
    coordinates.insert(Coordinate(50, 60));
    coordinates.insert(Coordinate(70, 80));
    coordinates.insert(Coordinate(10, 30));
    coordinates.insert(Coordinate(20, 40));

    cout << "COORDINATE INSERTION\n";
    cout << "--------------------\n";

    // Attempt to insert duplicate coordinates
    auto result1 = coordinates.insert(Coordinate(10, 20));
    auto result2 = coordinates.insert(Coordinate(30, 40));

    cout << "(10, 20): "
         << (result1.second ? "Inserted" : "Duplicate rejected")
         << endl;

    cout << "(30, 40): "
         << (result2.second ? "Inserted" : "Duplicate rejected")
         << endl;

    // Search for a specific coordinate
    Coordinate searchCoordinate(50, 60);

    auto it = coordinates.find(searchCoordinate);

    cout << "\nCOORDINATE SEARCH\n";
    cout << "-----------------\n";

    if (it != coordinates.end())
    {
        cout << "Coordinate found: ("
             << it->x << ", " << it->y << ")"
             << endl;
    }
    else
    {
        cout << "Coordinate not found.\n";
    }

    // Search for a coordinate that does not exist
    Coordinate missingCoordinate(90, 100);

    auto it2 = coordinates.find(missingCoordinate);

    if (it2 == coordinates.end())
    {
        cout << "Coordinate (90, 100) not found.\n";
    }

    // Display all unique coordinates
    cout << "\nALL UNIQUE COORDINATES\n";
    cout << "----------------------\n";

    for (const auto& coordinate : coordinates)
    {
        cout << "(" << coordinate.x
             << ", " << coordinate.y << ")"
             << endl;
    }

    cout << "\nTotal unique coordinates: "
         << coordinates.size() << endl;

    return 0;
}
/*
Expected Output
The iteration order of unordered_set is unspecified. One possible output is:
COORDINATE INSERTION
--------------------
(10, 20): Duplicate rejected
(30, 40): Duplicate rejected

COORDINATE SEARCH
-----------------
Coordinate found: (50, 60)
Coordinate (90, 100) not found.

ALL UNIQUE COORDINATES
----------------------
(20, 40)
(10, 30)
(70, 80)
(50, 60)
(30, 40)
(10, 20)

Total unique coordinates: 6

--------------------------
Understand the Concepts
A. What is a Coordinate?
A coordinate represents a position using two values:
- X: Horizontal position.
- Y: Vertical position.
For example:
Coordinate c1(10, 20);

This represents the point (10, 20).

Our structure:
struct Coordinate{
    int x;
    int y;

    Coordinate(int xValue, int yValue) : x(xValue), y(yValue)
    {
    }
};

The constructor initializes both coordinates using a member initializer list.

--------------------------
B. Why do we need custom hashing?
We want to store Coordinate objects inside an unordered_set.
unordered_set<Coordinate, CoordinateHash, CoordinateEqual> coordinates;

But Coordinate is a user-defined type. 
In C++14, the standard library does not provide a default hash function for this custom structure.

Therefore, we provide:
1. CoordinateHash — calculates the hash value.
2. CoordinateEqual — checks whether two coordinates are equal.
C. Understanding the custom hash function
struct CoordinateHash
{
    size_t operator()(const Coordinate& coordinate) const
    {
        size_t hashX = hash<int>()(coordinate.x);
        size_t hashY = hash<int>()(coordinate.y);

        return hashX ^ (hashY << 1);
    }
};

Let's understand it step by step.
Step 1: Calculate the hash of X
size_t hashX = hash<int>()(coordinate.x);

For coordinate (10, 20), this calculates the hash of 10.
Step 2: Calculate the hash of Y
size_t hashY = hash<int>()(coordinate.y);
This calculates the hash of 20.

Now we have:
hashX = hash(10)
hashY = hash(20)

Step 3: Combine both hash values
return hashX ^ (hashY << 1);

This combines both values into one hash value.
Operator	Meaning
^	        Bitwise XOR
<<	        Left shift

The expression shifts the bits of hashY one position to the left and 
combines them with hashX using XOR.

Coordinate hashing process
                  ---------------------------------
                  |      Coordinate (10, 20)      |
                  ---------------------------------
                  |  X = 10        |       Y = 20 |
                  | hash(10)       |      hash(20)|
                  ---------------------------------
                                   |
                                   v
                         hashX ^ (hashY << 1)
Combined hash value

Important: This is a simple hash-combination technique. 
Different coordinates can still generate the same hash value. 
That is acceptable because the equality function distinguishes them.


---------------------------------------
D. Understanding the custom equality function
struct CoordinateEqual{
    bool operator()(const Coordinate& c1, const Coordinate& c2) const{
        return c1.x == c2.x && c1.y == c2.y;
    }
};

This function compares both X and Y values.

Consider:
Coordinate c1(10, 20);
Coordinate c2(10, 20);

Comparison:
c1.x == c2.x && c1.y == c2.y

Result:
10 == 10  -> true
20 == 20  -> true

true && true -> true

Therefore, both coordinates are equal.

Now consider:
Coordinate c3(20, 10);

The comparison becomes:
(10, 20) != (20, 10)

These are different coordinates because both X and Y must match in their respective positions.

---------------------------------------
E. Why must hash and equality be consistent?
This is an important interview concept.

The following rule must always be satisfied:
If two coordinates are equal according to CoordinateEqual, they must produce the same hash value.

For example:
Coordinate c1(10, 20);
Coordinate c2(10, 20);


Both have the same X and Y values.
Therefore:
- Equality returns true.
- Both generate the same hash value.
However, two different coordinates can have the same hash value. 
This is called a hash collision.

The equality function checks whether they are actually equal.

---------------------------------------
F. Understanding the unordered_set declaration
unordered_set<Coordinate, CoordinateHash, CoordinateEqual> coordinates;

There are three template parameters:
Parameter	        Meaning
Coordinate	        Element type
CoordinateHash	    Custom hash function
CoordinateEqual	    Custom equality function

The container stores unique coordinate objects.

---------------------------------------
G. How duplicate coordinates are rejected
coordinates.insert(Coordinate(10, 20));

Now suppose we insert the same coordinate again:
auto result = coordinates.insert(Coordinate(10, 20));

The container:
1. Calculates the hash using X and Y.
2. Selects the appropriate bucket.
3. Uses the equality function to check for an existing equivalent coordinate.
4. Rejects the insertion if an equivalent coordinate already exists.

Check the insertion result:
result.second

- true: Coordinate inserted successfully.
- false: Duplicate coordinate rejected.

------------------------------
H. How to search for a coordinate
Coordinate searchCoordinate(50, 60);
auto it = coordinates.find(searchCoordinate);

The find() function searches using the complete coordinate.
Internally, it uses the custom hash and equality functions.

Check the result:
if (it != coordinates.end())

If found, access its values:
it->x
it->y

For example:
cout << it->x << ", " << it->y;

Output:
50, 60

------------------------------
Important Test Cases
First coordinate	Second coordinate	Expected result
(10,20)	            (10,20)	            Equal
(10,20)	            (20,10)	            Not equal
(10,20)	            (10,30)	            Not equal
(50,60)	            (50,60)	            Equal
(0,0)	            (0,0)	            Equal
(-10,20)	        (-10,20)	        Equal

5. Time Complexity
Let n represent the number of unique coordinates.
Operation	                Average case	Worst case
Insert	                    O(1)	        O(n)
Search (find)	            O(1)	        O(n)
Duplicate checking	        O(1)	        O(n)
Display all coordinates	    O(n)	        O(n)

------------------------------
Q1. Why do we need a custom hash function for Coordinate?
Because Coordinate is a user-defined type, and C++14 does not provide a standard hash 
function for it.

------------------------------
Q2. Why do we hash both X and Y?
Because a coordinate is identified by both values. 
Using both allows the hash function to take both parts of the coordinate into account.

------------------------------
Q3. Are (10,20) and (20,10) equal?
No. X and Y represent different positions. Both values must match in the same order.

------------------------------
Q4. Can two different coordinates have the same hash value?
Yes. This is called a hash collision. The equality function distinguishes them.

------------------------------
Q5. What happens if equal coordinates produce different hash values?
It violates the requirements of the unordered container and can cause incorrect lookup 
and duplicate handling.

------------------------------
Q6. Does unordered_set maintain sorted coordinates?
No. Its iteration order is unspecified.

------------------------------
Q7. What is the difference between Problem 36 and Problem 37?
Problem 36	            Problem 37
Uses pair<int,int>	    Uses custom Coordinate structure
Uses first and second	Uses x and y
Custom hash for a pair	Custom hash for a structure
Custom pair equality	Custom coordinate equality

Both use the same fundamental hashing approach.

Key takeaway: 
A coordinate is uniquely identified by the combination of X and Y. 
The custom hash function combines both values, while the equality function checks both values 
to prevent duplicate coordinates.
*/