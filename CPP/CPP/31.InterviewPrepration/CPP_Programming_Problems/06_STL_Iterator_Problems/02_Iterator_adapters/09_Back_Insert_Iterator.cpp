/*
Problem 9: Back Insert Iterator — Insert Elements into Vector
File: 09_Back_Insert_Iterator.cpp

Concepts: std::back_inserter, std::back_insert_iterator, std::copy.

Problem Statement
Copy elements from one vector to another using a back insert iterator.

Requirements
1. Create two integer vectors.
2. Initialize the destination vector with a few elements.
3. Use std::back_inserter() to append elements.
4. Use std::copy() to transfer elements.
5. Display the destination vector.
6. Demonstrate how the destination vector grows automatically.
*/


#include <iostream>
#include <vector>
#include <iterator>
#include <algorithm>

using namespace std;

int main()
{
    // Step 1: Create source vector
    vector<int> source = {10, 20, 30, 40, 50};

    // Step 2: Create destination vector
    vector<int> destination = {100, 200};

    // Display destination before copying
    cout << "Destination before copying: ";

    for (int value : destination)
    {
        cout << value << " ";
    }

    cout << "\nSize before copying: "
         << destination.size() << endl;

    // Step 3: Create back insert iterator
    back_insert_iterator<vector<int>> it(destination);

    // Step 4: Copy source elements into destination
    copy(source.begin(), source.end(), it);

    // Step 5: Display destination after copying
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
Destination before copying: 100 200
Size before copying: 2

Destination after copying: 100 200 10 20 30 40 50
Size after copying: 7


-------------------------------
Step-by-step explanation
Step 1: Create source vector
vector<int> source = {10, 20, 30, 40, 50};
Contains the elements that we want to copy.



Step 2: Create destination vector
vector<int> destination = {100, 200};
Initially, the destination contains two elements.
100  200



Step 3: Create back insert iterator
back_insert_iterator<vector<int>> it(destination);
Creates an iterator adapter associated with the destination vector.

Whenever we assign a value through this iterator, the value is appended to the end of the vector using push_back().



Step 4: Copy elements
copy(source.begin(), source.end(), it);
The copy() algorithm transfers elements from the source vector to the destination vector.

Internally, the back insert iterator appends each element.
Iteration	Element inserted	Destination vector
Initial	    —	                100, 200
1	        10	                100, 200, 10
2	        20	                100, 200, 10, 20
3	        30	                100, 200, 10, 20, 30
4	        40	                100, 200, 10, 20, 30, 40
5	        50	                100, 200, 10, 20, 30, 40, 50

Step 5: Demonstrate automatic growth
destination.size()
Before copying: 2
After copying: 7

The vector automatically increases its size as new elements are appended. 
You don't need to manually resize the vector or allocate additional space.


4. Important difference: Two ways to initialize
Both approaches work:

Approach 1: Using back_insert_iterator
back_insert_iterator<vector<int>> it(destination);
copy(source.begin(), source.end(), it);

Approach 2: Using back_inserter()
copy(source.begin(), source.end(), back_inserter(destination));
back_inserter() is a helper function that creates and returns a back_insert_iterator.

Interview question: 
Why do we use back_inserter() instead of simply passing destination.begin() to std::copy()?

Answer: destination.begin() points to an existing element. 
Writing through it overwrites existing elements and does not automatically increase the vector size. 
back_inserter() appends new elements using push_back(), allowing the vector to grow automatically.

-----------------------------------
Program 1: Using destination.begin()

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    vector<int> source = {10, 20, 30};
    vector<int> destination = {100, 200, 300, 400, 500};

    cout << "Before copying: ";
    for (int value : destination)
    {
        cout << value << " ";
    }

    cout << "\nSize before copying: " << destination.size() << endl;

    // Copy elements by overwriting existing elements
    copy(source.begin(), source.end(), destination.begin());

    cout << "\nAfter copying: ";
    for (int value : destination)
    {
        cout << value << " ";
    }
    cout << "\nSize after copying: " << destination.size() << endl;

    return 0;
}
Output
Before copying: 100 200 300 400 500
Size before copying: 5

After copying: 10 20 30 400 500
Size after copying: 5


Step-by-step execution
Initially:
destination = {100, 200, 300, 400, 500}

The copy operation:
copy(source.begin(), source.end(), destination.begin());

Overwrites existing elements one by one.
Iteration	Source element	Destination before	Destination after
1	        10	            100	                10
2	        20	            200	                20
3	        30	            300	                30

Final destination:
{10, 20, 30, 400, 500}

Why does the size remain 5?
Because we are replacing existing values, not inserting new elements.

----------------------------------
Scenario 2: Using back_inserter(destination)
Concept:
back_inserter(destination) creates a back insert iterator associated with the destination vector.

When std::copy() writes through this iterator:
- New elements are appended at the end.
- Existing elements are not overwritten.
- The vector size increases automatically.
- The vector does not need to be pre-sized.

Program 2: Using back_inserter()
#include <iostream>
#include <vector>
#include <iterator>
#include <algorithm>
using namespace std;

int main(){
    vector<int> source = {10, 20, 30};
    vector<int> destination = {100, 200, 300};

    cout << "Before copying: ";
    for (int value : destination)
    {
        cout << value << " ";
    }

    cout << "\nSize before copying: "<< destination.size() << endl;

    // Append elements at the end
    copy(source.begin(), source.end(),back_inserter(destination));

    cout << "\nAfter copying: ";
    for (int value : destination)
    {
        cout << value << " ";
    }
    cout << "\nSize after copying: "<< destination.size() << endl;

    return 0;
}

Output
Before copying: 100 200 300
Size before copying: 3

After copying: 100 200 300 10 20 30
Size after copying: 6

Step-by-step execution
Initially:
destination = {100, 200, 300}

The copy operation:
copy(source.begin(), source.end(), back_inserter(destination));

Internally, the back insert iterator appends elements using push_back().
Iteration	Source element	Destination after insertion
1	        10	            100, 200, 300, 10
2	        20	            100, 200, 300, 10, 20
3	        30	            100, 200, 300, 10, 20, 30

Final destination:
{100, 200, 300, 10, 20, 30}


Why does the size increase from 3 to 6?
Because each push_back() operation inserts a new element at the end of the vector.


Comparison	                 destination.begin()	                back_inserter()
Operation	                 Overwrites	                            Appends
Uses	                     Existing positions	                    End of container
Size increases?	             No	                                    Yes
Requires existing elements?	 Yes, enough writable elements	        No
Internal operation	         Assignment	                            push_back()


Important interview point
Consider this example:
vector<int> destination = {100, 200, 300};

// Valid: overwrites 3 existing elements
copy(source.begin(), source.end(), destination.begin());

// Valid: appends new elements
copy(source.begin(), source.end(), back_inserter(destination));


Remember this statement:
- destination.begin() → Copy into existing memory occupied by vector elements.
- back_inserter(destination) → Insert new elements at the end of the vector.

One important distinction: vector capacity and vector size are different. 
Even if a vector has enough capacity, destination.begin() cannot be used to write beyond its 
current size. back_inserter() handles insertion and size growth correctly.
*/