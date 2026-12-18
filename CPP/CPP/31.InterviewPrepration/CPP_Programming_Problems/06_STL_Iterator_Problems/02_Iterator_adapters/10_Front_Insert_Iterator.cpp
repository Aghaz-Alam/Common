/*
Problem 10: Front Insert Iterator — Insert Elements into List
File: 10_Front_Insert_Iterator.cpp

Concepts: std::front_inserter, std::front_insert_iterator, std::list.

Problem Statement
Insert elements at the beginning of a list using a front insert iterator.

Requirements
1. Create a source vector containing integers.
2. Create an empty std::list<int>.
3. Use std::front_inserter() with std::copy().
4. Display the destination list.
5. Demonstrate how inserting at the front changes the order of elements.
6. Explain why std::front_inserter() works with std::list but not with std::vector.
*/

#include <iostream>
#include <vector>
#include <list>
#include <iterator>
#include <algorithm>

using namespace std;

int main(){
    // Step 1: Create source vector
    vector<int> source = {10, 20, 30, 40, 50};

    // Step 2: Create an empty destination list
    list<int> destination;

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

    cout << "\nSize before copying: "<< destination.size() << endl;

    // Step 3: Insert elements at the front using front_inserter
    copy(source.begin(), source.end(),front_inserter(destination));

    // Step 4: Display destination list
    cout << "\nDestination after copying: ";

    for (int value : destination)
    {
        cout << value << " ";
    }

    cout << "\nSize after copying: "
         << destination.size() << endl;

    return 0;
}
/*
Output
Source elements: 10 20 30 40 50
Destination before copying:
Size before copying: 0

Destination after copying: 50 40 30 20 10
Size after copying: 5

-----------------------------
Step-by-step explanation
Step 1: Create source vector
vector<int> source = {10, 20, 30, 40, 50};
This vector contains the elements that we want to insert into the destination list.

Step 2: Create an empty destination list
list<int> destination;

Initially, the list is empty.
destination = {}


Step 3: Use front_inserter()
copy(source.begin(), source.end(), front_inserter(destination));

Here:
- source.begin() points to the first element.
- source.end() represents the position after the last element.
- front_inserter(destination) creates a front insert iterator associated with the destination list.
Whenever std::copy() writes an element through this iterator, it internally uses push_front().

--------------------------
4. How does the order change?
This is the most important concept in this program.

Initially:
Source:      10  20  30  40  50
Destination: EMPTY


Now, std::copy() reads elements from left to right, but front_inserter() inserts each element at the beginning.
Iteration	Element inserted	Destination list
Initial	    —	                Empty
1	        10	                10
2	        20	                20, 10
3	        30	                30, 20, 10
4	        40	                40, 30, 20, 10
5	        50	                50, 40, 30, 20, 10

Why does the order become reversed?
Because push_front() always inserts a new element before the existing first element.

For example:
destination.push_front(10);
destination.push_front(20);
destination.push_front(30);

Final result:
30 20 10

This is exactly what happens internally when we use front_inserter() with std::copy().

--------------------------------
Why does front_inserter() work with list but not vector?
This is an important interview question.

The reason is that different containers provide different insertion operations.
-----------
std::list
A list supports:
destination.push_front(10);

It can insert an element at the beginning efficiently.
Therefore, std::front_inserter() works with std::list.

-----------
std::vector
A vector does not provide:
destination.push_front(10); // Compilation error
The std::vector class does not have a push_front() member function.

Therefore, std::front_inserter() cannot be used with a vector.

-----------
Comparison
Feature	            std::list	std::vector
push_front()	    Yes	        No
push_back()	        Yes	        Yes
insert()	        Yes	        Yes
front_inserter()	Yes	        No
back_inserter()	    Yes	        Yes

----------------------------
6. How can we insert at the beginning of a vector?
Although std::vector does not support push_front(), we can use its insert() function.

Example:
#include <iostream>
#include <vector>
using namespace std;
int main()
{
    vector<int> numbers = {100, 200, 300};
    numbers.insert(numbers.begin(), 10);
    for (int value : numbers)
    {
        cout << value << " ";
    }

    return 0;
}
Output:
10 100 200 300


Here:
numbers.insert(numbers.begin(), 10);

inserts 10 at the beginning of the vector.
However, this is not std::front_inserter(). It is a direct positional insertion using vector::insert().

-----------------------------
7. Important interview questions
Q1. Why does front_inserter() reverse the order of elements?
Because every new element is inserted at the beginning using push_front(). 
Therefore, the last processed element becomes the first element.


Q2. Which internal operation does front_insert_iterator use?
It uses the container's push_front() operation.


Q3. Can we use front_inserter() with vector?

No. Vector does not provide push_front(). We can use insert() to insert at its beginning.

Q4. What is the difference between front_inserter() and back_inserter()?
- front_inserter() inserts at the beginning and reverses the insertion order.
- back_inserter() inserts at the end and preserves the insertion order.

Q5. Does front_inserter() require an empty list?
No. It also works with a non-empty list. New elements are inserted before the existing elements.


8. Final comparison: Back Insert vs Front Insert
Property	                Back Insert	        Front Insert
Adapter	                    back_inserter() 	front_inserter()
Internal operation	        push_back()	        push_front()
Insertion position	        End	                Beginning
Preserves source order?	    Yes	                No
Vector support	            Yes	                No
List support	            Yes	                Yes

Remember this concept:
back_inserter() → Insert at the end → Same order.
front_inserter() → Insert at the beginning → Reverse order.

This is the key difference you should understand before moving to std::insert_iterator.
*/