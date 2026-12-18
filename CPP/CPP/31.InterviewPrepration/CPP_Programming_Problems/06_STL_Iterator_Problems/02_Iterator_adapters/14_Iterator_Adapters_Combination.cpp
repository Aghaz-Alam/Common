/*
Problem 14: Combine Iterator Adapters
File: 14_Iterator_Adapters_Combination.cpp

Concepts: back_inserter, front_inserter, inserter, copy.

Problem Statement

Create a program demonstrating different iterator adapters with the same source collection.

Requirements
1. Create a source vector.
2. Copy elements into a destination vector using back_inserter.
3. Copy elements into a list using front_inserter.
4. Copy elements into another vector using inserter.
5. Display the results.
6. Compare insertion positions and element ordering.
*/


#include <iostream>
#include <vector>
#include <list>
#include <iterator>
#include <algorithm>

using namespace std;

int main()
{
    // Step 1: Create source vector
    vector<int> source = {10, 20, 30, 40, 50};

    // Step 2: Create destination containers
    vector<int> backDestination = {100, 200};

    list<int> frontDestination = {100, 200};

    vector<int> insertDestination = {100, 200, 300, 400};

    // Display source elements
    cout << "Source elements: ";

    for (int value : source)
    {
        cout << value << " ";
    }

    // Step 3: Use back_inserter()
    copy(source.begin(), source.end(),
         back_inserter(backDestination));

    // Step 4: Use front_inserter()
    copy(source.begin(), source.end(),
         front_inserter(frontDestination));

    // Step 5: Identify position for inserter()
    // Position before element 300
    vector<int>::iterator position =
        insertDestination.begin() + 2;

    // Insert source elements at specified position
    copy(source.begin(), source.end(),
         inserter(insertDestination, position));

    // Step 6: Display back insert result
    cout << "\n\nBack Insert Iterator: ";

    for (int value : backDestination)
    {
        cout << value << " ";
    }

    // Step 7: Display front insert result
    cout << "\nFront Insert Iterator: ";

    for (int value : frontDestination)
    {
        cout << value << " ";
    }

    // Step 8: Display insert iterator result
    cout << "\nInsert Iterator: ";

    for (int value : insertDestination)
    {
        cout << value << " ";
    }

    return 0;
}
/*
Expected output
Source elements: 10 20 30 40 50

Back Insert Iterator: 100 200 10 20 30 40 50
Front Insert Iterator: 50 40 30 20 10 100 200
Insert Iterator: 100 200 10 20 30 40 50 300 400


Step-by-step explanation
Step 1: Create source vector
vector<int> source = {10, 20, 30, 40, 50};

This is our common source collection.

All three iterator adapters will copy elements from this vector.

-----------------------
Step 2: Create three destination containers
vector<int> backDestination = {100, 200};
list<int> frontDestination = {100, 200};
vector<int> insertDestination = {100, 200, 300, 400};

Initially:
Source:
10 20 30 40 50

Back destination:
100 200

Front destination:
100 200

Insert destination:
100 200 300 400

Notice that all three destination containers already contain some elements.


Step 3: Demonstrate back_inserter()
copy(source.begin(), source.end(), back_inserter(backDestination));

What happens?
back_inserter() inserts every source element at the end of the destination vector.

Internally, it uses push_back().
Iteration	Inserted element	Destination
Initial     —	                100, 200
1	        10	                100, 200, 10
2	        20	                100, 200, 10, 20
3	        30	                100, 200, 10, 20, 30
4	        40	                100, 200, 10, 20, 30, 40
5	        50	                100, 200, 10, 20, 30, 40, 50

Back insertion
100 200 10  20  30  40  50

New elements are appended at the end. Source order is preserved.
Final result:
100 200 10 20 30 40 50

Step 4: Demonstrate front_inserter()
copy(source.begin(), source.end(), front_inserter(frontDestination));

What happens?
front_inserter() inserts every source element at the beginning of the destination list.

Internally, it uses push_front().
Iteration	Inserted element	Destination
Initial	    —	                100, 200
1	        10	                10, 100, 200
2	        20	                20, 10, 100, 200
3	        30	                30, 20, 10, 100, 200
4	        40	                40, 30, 20, 10, 100, 200
5	        50	                50, 40, 30, 20, 10, 100, 200

Front insertion
50 40 30 20 10 100 200

New elements are inserted at the beginning. Source order is reversed.
Final result:
50 40 30 20 10 100 200


Why is the order reversed?
Because every new element is inserted before the existing first element.
The last processed source element (50) becomes the first element of the destination list.

Step 5: Demonstrate inserter()
First, identify the insertion position:
vector<int>::iterator position = insertDestination.begin() + 2;

Our initial vector is:
100 200 300 400

begin() + 2 points to the position before 300.

Now execute:
copy(source.begin(), source.end(),inserter(insertDestination, position));


What happens?
inserter() inserts new elements at the specified position.

Internally, it uses the container's insert() operation and advances its insertion position after each insertion.
Iteration	Inserted element	Destination
Initial	    —	                100, 200, 300, 400
1	        10	                100, 200, 10, 300, 400
2	        20	                100, 200, 10, 20, 300, 400
3	        30	                100, 200, 10, 20, 30, 300, 400
4	        40	                100, 200, 10, 20, 30, 40, 300, 400
5	        50	                100, 200, 10, 20, 30, 40, 50, 300, 400

Positional insertion
100 200 10 20 30 40 50 300 400

New elements are inserted before 300. Source order is preserved.
Final result:
100 200 10 20 30 40 50 300 400



5. Final comparison of all three iterator adapters
Feature	            back_inserter()	        front_inserter()	    inserter()
Insertion position	End	                    Beginning	            Specified position
Internal operation	push_back()	            push_front()	        insert()
Source order	    Preserved	            Reversed	            Preserved
Container used here	Vector	                List	                Vector
Vector support	    Yes	                    No	                    Yes
List support	    Yes	                    Yes	                    Yes

6. Important interview questions
Q1. Why does front_inserter() reverse the order of elements?
Because every new element is inserted at the beginning using push_front(). 
Therefore, the last inserted element becomes the first element.


Q2. Why do back_inserter() and inserter() preserve the source order?
Because both insert each new element after the previously inserted element.


Q3. Can we use inserter() with a vector?
Yes. A vector supports positional insertion through its insert() member function.


Q4. Can we use front_inserter() with a vector?
No. Vector does not provide push_front().


Q5. What happens if we use destination.end() with inserter()?
Elements are inserted at the end, preserving source order. 
Its resulting element order is the same as back_inserter() for this use case.
inserter(destination, destination.end());
*/