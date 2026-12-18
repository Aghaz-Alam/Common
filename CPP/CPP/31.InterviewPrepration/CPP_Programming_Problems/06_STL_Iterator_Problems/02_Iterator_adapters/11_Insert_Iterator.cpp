/*
Problem 11: Insert Iterator — Insert at a Specific Position
File: 11_Insert_Iterator.cpp

Concepts: std::inserter, std::insert_iterator, Positional Insertion.

Problem Statement
Insert elements from one vector into another vector at a specified position.

Requirements
1. Create two vectors.
2. Identify a position in the destination vector.
3. Use std::inserter() to insert source elements.
4. Preserve the order of inserted elements.
5. Display the final destination vector.
6. Compare std::inserter() with std::back_inserter().
*/


#include <iostream>
#include <vector>
#include <iterator>
#include <algorithm>
using namespace std;

int main()
{
    // Step 1: Create source vector
    vector<int> source = {10, 20, 30};

    // Step 2: Create destination vector
    vector<int> destination = {100, 200, 300, 400};

    cout << "Source elements: ";

    for (int value : source)
    {
        cout << value << " ";
    }

    cout << "\nDestination before copying: ";

    for (int value : destination)
    {
        cout << value << " ";
    }

    cout << "\nSize before copying: " << destination.size() << endl;

    // Step 3: Identify insertion position
    // Position before element 300
    vector<int>::iterator position = destination.begin() + 2;

    // Step 4: Insert source elements at specified position
    copy(source.begin(), source.end(), inserter(destination, position));

    // Step 5: Display destination vector
    cout << "\nDestination after copying: ";

    for (int value : destination)
    {
        cout << value << " ";
    }

    cout << "\nSize after copying: " << destination.size() << endl;

    return 0;
}
/*
Output
Source elements: 10 20 30
Destination before copying: 100 200 300 400
Size before copying: 4

Destination after copying: 100 200 10 20 30 300 400
Size after copying: 7

------------------------
Step-by-step explanation
Step 1: Create source vector
vector<int> source = {10, 20, 30};
These are the elements that we want to insert.


Step 2: Create destination vector
vector<int> destination = {100, 200, 300, 400};
Initially:
100  200  300  400


Step 3: Identify insertion position
vector<int>::iterator position = destination.begin() + 2;
Let's understand this:
Iterator expression	Position
destination.begin()	Before 100
destination.begin() + 1	Before 200
destination.begin() + 2	Before 300
destination.begin() + 3	Before 400
destination.end()	After 400
We selected:
destination.begin() + 2
Therefore, the new elements will be inserted before 300.
Initial destination vector
100 200 300 400
Insertion position: Before 300

Step 4: Use std::inserter() with std::copy()
copy(source.begin(), source.end(), inserter(destination, position));

Here:
- source.begin() identifies the first source element.
- source.end() identifies the position after the last source element.
- inserter(destination, position) creates an insert iterator at the specified position.

6. How does insert_iterator preserve the order?
This is the most important concept.

Initially:
destination = {100, 200, 300, 400}
source      = {10, 20, 30}

The elements are processed as follows:
Iteration	Element inserted	Destination
Initial	    —	                100, 200, 300, 400
1	        10	                100, 200, 10, 300, 400
2	        20	                100, 200, 10, 20, 300, 400
3	        30	                100, 200, 10, 20, 30, 300, 400

Final destination vector
100 200 10 20 30 300 400
Green = newly inserted elements. Blue = original elements.

Why is the order preserved?
The insert iterator internally performs two operations:
1. Inserts the new element before its current position.
2. Advances its stored insertion position to immediately after the newly inserted element.

Conceptually, it behaves like:
position = destination.insert(position, value);
++position;
This ensures that the next element is inserted after the previously inserted element.

Therefore, the original source order is maintained.

------------------------
7. Comparison: inserter() vs back_inserter()
Both are insertion iterator adapters, but their insertion positions are different.
Scenario A: Using inserter()
copy(source.begin(), source.end(), inserter(destination, destination.begin() + 2));
Output:
100 200 10 20 30 300 400
Elements are inserted at the specified position.

Scenario B: Using back_inserter()
copy(source.begin(), source.end(), back_inserter(destination));

Assuming the original destination is {100, 200, 300, 400}:
Output:
100 200 300 400 10 20 30

Elements are appended at the end.
Final comparison:
Feature	                    inserter()	            back_inserter()
Iterator adapter	        insert_iterator	        back_insert_iterator
Insertion position	        Specified position	    End
Internal operation	        insert()	            push_back()
Preserves source order	    Yes	                    Yes
Vector support	            Yes	                    Yes
List support	            Yes                 	Yes
Size increases	            Yes	                    Yes



Q1. What is the purpose of std::inserter()?
It creates an insert iterator that inserts elements at a specified position in a container.


Q2. Does std::inserter() preserve the source order?
Yes. It advances its insertion position after every insertion, so elements maintain their original order.


Q3. What happens if we use destination.end() as the insertion position?
Elements are inserted at the end, making its behaviour similar to back_inserter().
inserter(destination, destination.end());


Q4. What is the difference between insert_iterator and back_insert_iterator?
insert_iterator inserts at a specified position using insert(), whereas back_insert_iterator always appends using push_back().



Q5. Can we use std::inserter() with std::list?
Yes. std::list supports positional insertion through its insert() member function.


9. Quick revision of the three insertion adapters
Adapter	                Insertion position	                Element order
back_inserter()	        End	                                Preserved
front_inserter()	    Beginning	                        Reversed
inserter()	            Specified position	                Preserved

Remember these three rules:
- back_inserter() → Insert at the back.
- front_inserter() → Insert at the front.
- inserter() → Insert wherever you specify.

The next iterator adapter to study is std::istream_iterator, 
which is used to read data from input streams using iterator operations.
*/