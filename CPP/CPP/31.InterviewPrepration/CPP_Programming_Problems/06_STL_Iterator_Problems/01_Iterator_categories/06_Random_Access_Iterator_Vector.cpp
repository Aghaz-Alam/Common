/*
Problem 6: Random Access Iterator — Vector Navigation
File: 06_Random_Access_Iterator_Vector.cpp

Concepts: Random Access Iterator, Iterator Arithmetic, +, -, +=, -=, Difference Operator.

Problem Statement
Create a program demonstrating random access iterator operations.

Requirements
1. Create a vector containing ten integers.
2. Initialize an iterator using begin().
3. Access the fifth element using iterator arithmetic.
4. Move the iterator forward using +=.
5. Move the iterator backward using -=.
6. Calculate the distance between two iterators.
7. Compare two iterators using relational operators.
*/

#include <iostream>
#include <vector>

int main() {

    // Step 1: Create a vector containing ten integers
    std::vector<int> numbers = {
        10, 20, 30, 40, 50,
        60, 70, 80, 90, 100
    };

    // Step 2: Initialize an iterator using begin()
    std::vector<int>::iterator it = numbers.begin();

    std::cout << "Original Vector Elements:\n";

    for (int number : numbers) {
        std::cout << number << " ";
    }

    // Step 3: Access the fifth element using iterator arithmetic
    std::cout << "\n\nAccessing Fifth Element:\n";

    std::cout << "Fifth Element: " << *(it + 4) << '\n';

    // Step 4: Move the iterator forward using +=
    std::cout << "\nDemonstrating += Operator:\n";

    it = numbers.begin();

    std::cout << "Current Element: " << *it << '\n';

    it += 3;

    std::cout << "After it += 3: " << *it << '\n';

    // Step 5: Move the iterator backward using -=
    std::cout << "\nDemonstrating -= Operator:\n";

    it -= 2;

    std::cout << "After it -= 2: " << *it << '\n';

    // Step 6: Calculate the distance between two iterators
    std::cout << "\nDemonstrating Iterator Difference:\n";

    std::vector<int>::iterator first = numbers.begin();
    std::vector<int>::iterator last = numbers.begin() + 7;

    std::cout << "First Iterator Element: " << *first << '\n';
    std::cout << "Last Iterator Element: " << *last << '\n';

    std::cout << "Distance Between Iterators: "
              << last - first << '\n';

    // Step 7: Compare two iterators using relational operators
    std::cout << "\nDemonstrating Iterator Comparison:\n";

    std::vector<int>::iterator it1 = numbers.begin() + 2;
    std::vector<int>::iterator it2 = numbers.begin() + 5;

    std::cout << "First Iterator Value: " << *it1 << '\n';
    std::cout << "Second Iterator Value: " << *it2 << '\n';

    if (it1 < it2) {
        std::cout << "it1 is before it2.\n";
    }

    if (it1 > it2) {
        std::cout << "it1 is after it2.\n";
    }

    if (it1 <= it2) {
        std::cout << "it1 is before or equal to it2.\n";
    }

    if (it1 != it2) {
        std::cout << "Both iterators are different.\n";
    }

    return 0;
}
/*
Expected output
Original Vector Elements:
10 20 30 40 50 60 70 80 90 100

Accessing Fifth Element:
Fifth Element: 50

Demonstrating += Operator:
Current Element: 10
After it += 3: 40

Demonstrating -= Operator:
After it -= 2: 20

Demonstrating Iterator Difference:
First Iterator Element: 10
Last Iterator Element: 80
Distance Between Iterators: 7

Demonstrating Iterator Comparison:
First Iterator Value: 30
Second Iterator Value: 60
it1 is before it2.
it1 is before or equal to it2.
Both iterators are different.


-----------------------------
What is a Random Access Iterator?
A random access iterator allows us to move through elements in both directions and 
directly access any position without traversing all the previous elements.

It supports:
- Dereferencing using *.
- Increment using ++.
- Decrement using --.
- Addition using +.
- Subtraction using -.
- Compound assignment using += and -=.
- Iterator difference using it2 - it1.
- Relational comparisons using <, >, <=, and >=.

Examples of containers supporting random access iterators:
- std::vector
- std::deque
- std::array

------------------------------
Understanding iterator arithmetic
This is the most important concept in this program.

A. Accessing the fifth element
std::cout << *(it + 4);
Remember that begin() points to the first element.
Position	    Iterator expression	        Value
First	        it + 0	                    10
Second	        it + 1	                    20
Third	        it + 2	                    30
Fourth	        it + 3	                    40
Fifth	        it + 4	                    50

-----------------------
Why + 4 instead of + 5?
Because iterator offsets start at zero.
Iterator positions
10  20  30  40  50  60  70  80  90  100
0   1   2   3   4   5   6   7   8   9

it + 4 points to 50 (the fifth element).

-------------------
B. Moving forward using +=
it = numbers.begin();
it += 3;
This moves the iterator forward by three positions.

10 -> 20 -> 30 -> 40
                  ^
                  it
The iterator points to 40.

-----------------------
C. Moving backward using -=
it -= 2;
This moves the iterator backward by two positions.

10 -> 20 -> 30 -> 40
      ^
      it
Now the iterator points to 20.

--------------------------
Understanding iterator difference
std::vector<int>::iterator first = numbers.begin();
std::vector<int>::iterator last = numbers.begin() + 7;
std::cout << last - first;
Output:
7

Why?
- first points to position 0.
- last points to position 7.
- The difference is 7 - 0 = 7.
The difference between two iterators gives the number of positions separating them.

Important: The iterators must belong to the same container (or refer to its valid range). 
Subtracting unrelated iterators is undefined behavior.

-------------------------------------
Understanding iterator comparisons
Random access iterators support relational comparisons.
if (it1 < it2)

This checks whether it1 points to a position before it2.
Operator	    Meaning
it1 == it2	    Both iterators point to the same position.
it1 != it2	    Iterators point to different positions.
it1 < it2	    it1 is before it2.
it1 > it2	    it1 is after it2.
it1 <= it2	    it1 is before or equal to it2.
it1 >= it2	    it1 is after or equal to it2.

------------------------------------
Q1. What is a random access iterator?
An iterator that allows direct access to any position using iterator arithmetic, 
without traversing all preceding elements.


Q2. What is the difference between a bidirectional iterator and a random access iterator?
A bidirectional iterator supports forward and backward movement. 
A random access iterator additionally supports jumping directly to positions using arithmetic.


Q3. Can we use it + 5 with std::list?
No. std::list supports bidirectional iterators, not random access iterators.


Q4. What is the difference between it + 5 and it += 5?
- it + 5 returns another iterator five positions ahead without changing it.
- it += 5 moves the existing iterator five positions ahead.


Q5. What does it2 - it1 return?
It returns the number of positions between two compatible random access iterators. 
Its type is difference_type, not necessarily int.


Q6. Why is random access efficient in a vector?
A vector stores elements contiguously in memory. 
Its iterator can calculate the address of an element directly using an offset.


8. Iterator category comparison
Iterator	        Forward	        Backward	    Direct access
Input	            Yes	            No	            No
Output	            Yes	            No	            No
Forward	            Yes	            No	            No
Bidirectional	    Yes	            Yes	            No
Random Access	    Yes	            Yes	            Yes

Key takeaway:
Random access iterators support all the basic operations of bidirectional iterators, 
plus direct navigation using +, -, +=, -=, iterator difference, and relational comparisons.
*/