/*
Problem 7: Compare Iterator Categories
File: 07_Compare_Iterator_Categories.cpp

Concepts: Input, Output, Forward, Bidirectional, Random Access Iterators.

Problem Statement
Create a program that demonstrates the differences between iterator categories.

Requirements
1. Create an istream_iterator to read values.
2. Create an ostream_iterator to display values.
3. Use a forward_list to demonstrate forward traversal.
4. Use a list to demonstrate bidirectional traversal.
5. Use a vector to demonstrate random access.
6. Demonstrate the operations supported by each iterator category.
7. Explain which operations are not supported by each category.
*/


#include <iostream>
#include <vector>
#include <list>
#include <forward_list>
#include <iterator>
#include <algorithm>
#include <sstream>

int main() {

    // ==========================================
    // 1. INPUT ITERATOR
    // ==========================================

    std::cout << "===== INPUT ITERATOR =====\n";

    // Create an input stream containing integers
    std::istringstream inputStream("10 20 30 40 50");

    // Create input iterators
    std::istream_iterator<int> input(inputStream);
    std::istream_iterator<int> inputEnd;

    // Store input values in a vector
    std::vector<int> numbers;

    while (input != inputEnd) {
        numbers.push_back(*input);
        ++input;
    }

    std::cout << "Values Read: ";

    for (int number : numbers) {
        std::cout << number << " ";
    }

    std::cout << "\nInput Iterator supports reading and incrementing.\n";


    // ==========================================
    // 2. OUTPUT ITERATOR
    // ==========================================

    std::cout << "\n===== OUTPUT ITERATOR =====\n";

    // Create an output iterator connected to std::cout
    std::ostream_iterator<int> output(std::cout, " ");

    std::cout << "Displaying Values: ";

    // Copy vector elements to standard output
    std::copy(numbers.begin(), numbers.end(), output);

    std::cout << "\nOutput Iterator supports writing and incrementing.\n";


    // ==========================================
    // 3. FORWARD ITERATOR
    // ==========================================

    std::cout << "\n===== FORWARD ITERATOR =====\n";

    // Create a forward list
    std::forward_list<int> forwardNumbers = {
        10, 20, 30, 40, 50
    };

    std::forward_list<int>::iterator fit = forwardNumbers.begin();

    std::cout << "Forward Traversal: ";

    while (fit != forwardNumbers.end()) {
        std::cout << *fit << " ";
        ++fit;
    }

    std::cout << "\nDemonstrating Forward Iterator Operations:\n";

    fit = forwardNumbers.begin();

    std::cout << "Current Element: " << *fit << '\n';

    ++fit;

    std::cout << "After Increment: " << *fit << '\n';

    std::cout << "Forward Iterator supports multiple forward passes.\n";


    // ==========================================
    // 4. BIDIRECTIONAL ITERATOR
    // ==========================================

    std::cout << "\n===== BIDIRECTIONAL ITERATOR =====\n";

    // Create a doubly linked list
    std::list<int> listNumbers = {
        10, 20, 30, 40, 50
    };

    std::list<int>::iterator bit = listNumbers.begin();

    std::cout << "Forward Traversal: ";

    for (bit = listNumbers.begin();
         bit != listNumbers.end(); ++bit) {

        std::cout << *bit << " ";
    }

    std::cout << "\nBackward Traversal: ";

    for (bit = listNumbers.end();
         bit != listNumbers.begin();) {

        --bit;
        std::cout << *bit << " ";
    }

    std::cout << "\nDemonstrating Bidirectional Operations:\n";

    bit = listNumbers.begin();

    std::cout << "Current Element: " << *bit << '\n';

    ++bit;

    std::cout << "After Increment: " << *bit << '\n';

    --bit;

    std::cout << "After Decrement: " << *bit << '\n';


    // ==========================================
    // 5. RANDOM ACCESS ITERATOR
    // ==========================================

    std::cout << "\n===== RANDOM ACCESS ITERATOR =====\n";

    // Create a vector
    std::vector<int>::iterator rit = numbers.begin();

    std::cout << "Original Vector: ";

    for (int number : numbers) {
        std::cout << number << " ";
    }

    // Direct access using iterator arithmetic
    std::cout << "\nFifth Element: " << *(rit + 4) << '\n';

    // Move forward
    rit += 3;

    std::cout << "After rit += 3: " << *rit << '\n';

    // Move backward
    rit -= 2;

    std::cout << "After rit -= 2: " << *rit << '\n';

    // Iterator difference
    std::vector<int>::iterator first = numbers.begin();
    std::vector<int>::iterator last = numbers.begin() + 4;

    std::cout << "Distance Between Iterators: "
              << last - first << '\n';

    // Iterator comparison
    if (first < last) {
        std::cout << "First iterator is before last iterator.\n";
    }

    std::cout << "Random Access Iterator supports direct navigation.\n";


    // ==========================================
    // 6. FINAL SUMMARY
    // ==========================================

    std::cout << "\n===== ITERATOR CATEGORY SUMMARY =====\n";

    std::cout << "Input Iterator         : Read forward\n";
    std::cout << "Output Iterator        : Write forward\n";
    std::cout << "Forward Iterator       : Read/write forward\n";
    std::cout << "Bidirectional Iterator : Forward and backward\n";
    std::cout << "Random Access Iterator : Direct access and arithmetic\n";

    return 0;
}
/*
Expected output
===== INPUT ITERATOR =====
Values Read: 10 20 30 40 50
Input Iterator supports reading and incrementing.

===== OUTPUT ITERATOR =====
Displaying Values: 10 20 30 40 50
Output Iterator supports writing and incrementing.

===== FORWARD ITERATOR =====
Forward Traversal: 10 20 30 40 50
Demonstrating Forward Iterator Operations:
Current Element: 10
After Increment: 20
Forward Iterator supports multiple forward passes.

===== BIDIRECTIONAL ITERATOR =====
Forward Traversal: 10 20 30 40 50
Backward Traversal: 50 40 30 20 10
Demonstrating Bidirectional Operations:
Current Element: 10
After Increment: 20
After Decrement: 10

===== RANDOM ACCESS ITERATOR =====
Original Vector: 10 20 30 40 50
Fifth Element: 50
After rit += 3: 40
After rit -= 2: 20
Distance Between Iterators: 4
First iterator is before last iterator.
Random Access Iterator supports direct navigation.

===== ITERATOR CATEGORY SUMMARY =====
Input Iterator         : Read forward
Output Iterator        : Write forward
Forward Iterator       : Read/write forward
Bidirectional Iterator : Forward and backward
Random Access Iterator : Direct access and arithmetic

------------------------------
Understanding all five iterator categories
A. Input Iterator
Purpose: Read values from a source one at a time.

Example:
std::istream_iterator<int> input(inputStream);

int value = *input;
++input;

Supported operations:
- *it — Read the current value.
- ++it — Move forward.
- it != end — Compare with the end iterator.

Not supported:
- --it — Backward traversal.
- it + 3 — Random access.
- Writing through the iterator.

Example: std::istream_iterator<int>

----------------------------
B. Output Iterator
Purpose: Write values into a destination.

Example:
std::ostream_iterator<int> output(std::cout, " ");

*output = 100;
++output;

Supported operations:
- *it = value — Write a value.
- ++it — Move forward.

Not supported:
- Reading the stored value using *it.
- Backward traversal.
- Random access.

Example: std::ostream_iterator<int>

---------------------------------
C. Forward Iterator
Purpose: Read and write elements while moving only forward.

Example:
std::forward_list<int> numbers = {10, 20, 30};
std::forward_list<int>::iterator it = numbers.begin();
std::cout << *it;

++it;

Supported operations:
- *it — Access the current element.
- ++it — Move forward.
- Multiple passes through the range using separate traversals.

Not supported:
- --it — Backward traversal.
- it + 3 — Random access.

Example: std::forward_list<int>::iterator

-------------------------------
D. Bidirectional Iterator
Purpose: Traverse elements in both forward and backward directions.

Example:
std::list<int> numbers = {10, 20, 30};
std::list<int>::iterator it = numbers.begin();

++it;  // Move forward
--it;  // Move backward

Supported operations:
- *it
- ++it
- --it
- it++
- it--

Not supported:
- it + 3
- it - 2
- it += 3
- it -= 2

Example: std::list<int>::iterator

-----------------------------
E. Random Access Iterator
Purpose: Directly access any position using iterator arithmetic.

Example:
std::vector<int> numbers = {10, 20, 30, 40, 50};
std::vector<int>::iterator it = numbers.begin();
std::cout << *(it + 3);

Output:
40

Supported operations:
- *it
- ++it, --it
- it + n, it - n
- it += n, it -= n
- it2 - it1
- it1 < it2, it1 > it2

Example: std::vector<int>::iterator

-------------------------------
Complete iterator category comparison
This table is particularly important for interviews.
Operation	        Input	        Output	        Forward	    Bidirectional	    Random Access
Read *it	        Yes	            No	            Yes	        Yes	                Yes
Write *it = value	No	            Yes	            Yes*	    Yes*	            Yes*
++it	            Yes	            Yes	            Yes	        Yes	                Yes
--it	            No	            No	            No	        Yes	                Yes
it + n	            No	            No	            No	        No	                Yes
it - n	            No	            No	            No	        No	                Yes
it += n	            No	            No	            No	        No	                Yes
it -= n	            No	            No	            No	        No	                Yes
it2 - it1	        No	            No	            No	        No	                Yes
Multiple passes	    No guarantee    No guarantee	Yes	        Yes	                Yes

*Writing is supported when the underlying iterator refers to modifiable elements. 
Const iterators do not permit writing.

-------------------------
Important distinction: Input vs. Forward Iterator
Both support reading and incrementing, but there is an important difference.
Feature	Input Iterator	Forward Iterator
Reading	Yes	Yes
Increment	Yes	Yes
Backward traversal	No	No
Multiple independent passes	Not guaranteed	Yes
Multi-pass guarantee	No	Yes

For example, std::istream_iterator is designed for single-pass input, 
whereas std::forward_list iterators support multiple passes.

----------------------------------
Q1. Which iterator category is the most powerful among these five?
Random access iterator. It supports all the navigation capabilities of the lower categories, 
plus direct access and iterator arithmetic.


Q2. Can we use it + 5 with std::list?
No. std::list provides bidirectional iterators, which do not support random access arithmetic.


Q3. Can we use std::find() with all five iterator categories?
Yes, provided the iterator is used with a valid range and supports the required input-iterator 
operations. std::find() requires an input iterator.


Q4. Which iterator supports multiple passes?
Forward, bidirectional, and random access iterators.


Q5. Why is std::vector associated with random access iterators?
Because its elements are stored contiguously in memory, 
allowing direct navigation to any valid element position.


Q6. What is the difference between an iterator and an iterator category?
An iterator is an object used to access and navigate through elements. 
An iterator category describes the operations and traversal capabilities that iterator supports.


7. Final learning summary
Five Iterator Categories
1. Input Iterator
   Read
   Reads data in a single pass.
   
   Example: istream_iterator
2. Output Iterator
   Write
   Writes data to a destination.
   
   Example: ostream_iterator
3. Forward Iterator
   Forward
   Reads/writes and supports multiple passes.
   
   Example: forward_list
4. Bidirectional Iterator
   Forward + Backward
   Supports both ++ and --.
   
   Example: list
5. Random Access Iterator
   Direct Navigation
   Supports iterator arithmetic and direct access.
   
   Example: vector, deque, array

Important C++ interview note: These are the traditional five iterator categories. 
C++20 also introduced the iterator concepts input_iterator, output_iterator, forward_iterator, bidirectional_iterator, random_access_iterator, and contiguous_iterator. We will cover those separately when studying C++20 concepts.
*/