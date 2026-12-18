/*
Problem 12: Stream Iterator — File or Console Data Transfer
File: 12_Stream_Iterator_Data_Transfer.cpp

Concepts: std::istream_iterator, std::ostream_iterator, Stream Processing, std::copy.

Problem Statement

Read integers from an input stream and write them to an output stream using iterator adapters.

Requirements
1. Read integer values using std::istream_iterator.
2. Store the values in a vector.
3. Copy the vector contents using std::ostream_iterator.
4. Display the values with a separator.
5. Calculate the total number of elements.
6. Demonstrate how stream iterators connect STL algorithms with input and output streams.



1. Definition
Stream iterators are iterator adapters that connect C++ input/output streams with STL containers and algorithms.

C++ provides two important stream iterators:
1. std::istream_iterator
An istream_iterator is an input iterator adapter used to read data from an input stream, such as std::cin or std::ifstream.
It uses the extraction operator (>>) internally to read values.

2. std::ostream_iterator
An ostream_iterator is an output iterator adapter used to write data to an output stream, such as std::cout or std::ofstream.

It uses the insertion operator (<<) internally to write values.
Important points
- istream_iterator reads data from an input stream.
- ostream_iterator writes data to an output stream.
- Both can be used with STL algorithms such as std::copy().
- istream_iterator can transfer input values into a container.
- ostream_iterator can display container elements.
- Both are declared in the <iterator> header.

2. Syntax
Input iterator:
std::istream_iterator<DataType> input(cin);


End-of-stream iterator:
std::istream_iterator<DataType> end;


Output iterator:
std::ostream_iterator<DataType> output(cout);


Output iterator with separator:
std::ostream_iterator<DataType> output(cout, " ");
*/


#include <iostream>
#include <vector>
#include <iterator>
#include <algorithm>

using namespace std;

int main()
{
    // Step 1: Create an empty vector
    vector<int> numbers;

    // Step 2: Create input stream iterator
    cout << "Enter integers (Press Ctrl+D to stop): ";
    istream_iterator<int> input(cin);

    // Step 3: Create end-of-stream iterator
    istream_iterator<int> end;

    // Step 4: Read input and store elements in vector
    copy(input, end, back_inserter(numbers));

    // Step 5: Display vector elements using ostream_iterator
    cout << "\nEntered elements: ";
    ostream_iterator<int> output(cout, " ");

    copy(numbers.begin(), numbers.end(), output);

    // Step 6: Calculate total number of elements
    cout << "\nTotal number of elements: " << numbers.size() << endl;

    return 0;
}
/*
Output
Input:
Enter integers (Press Ctrl+D to stop): 10 20 30 40 50
After entering the numbers, press Ctrl+D on Linux to signal end-of-file.

Output:
Entered elements: 10 20 30 40 50
Total number of elements: 5

--------------------------
Step-by-step explanation
Step 1: Create an empty vector
vector<int> numbers;


We create an empty vector to store the integers received from the input stream.

Initially:
numbers = {}

------------------------------
Step 2: Create istream_iterator
istream_iterator<int> input(cin);


Here:
- istream_iterator<int> specifies that we want to read integer values.
- cin represents the standard input stream.
- input is the iterator that reads integers from the console.
Whenever the iterator is constructed or incremented, it reads an integer from the input stream.

-------------------------------
Step 3: Create end-of-stream iterator
istream_iterator<int> end;

This creates a default-constructed input iterator.

It represents the end-of-stream condition.

When the input stream reaches EOF or encounters an extraction failure, the input iterator becomes equal to this end iterator.

-------------------------
Step 4: Read input and store elements
copy(input, end, back_inserter(numbers));


This is the most important statement in this program.

Let's understand each argument:
Argument	Purpose
input	Reads integers from the input stream
end	Identifies the end of input
back_inserter(numbers)	Appends read integers into the vector

How does it work?

Suppose the user enters:
10 20 30 40 50


The copy() algorithm reads each integer through istream_iterator and inserts it into the vector through back_inserter().

The vector grows automatically.
Iteration	Read value	Vector
Initial	—	Empty
1	10	10
2	20	10, 20
3	30	10, 20, 30
4	40	10, 20, 30, 40
5	50	10, 20, 30, 40, 50

Final vector:
numbers = {10, 20, 30, 40, 50}


---------------------------
Step 5: Create ostream_iterator
ostream_iterator<int> output(cout, " ");


Here:
- ostream_iterator<int> specifies that we want to write integer values.
- cout represents the standard output stream.
- " " specifies the separator between elements.


-----------------------
Step 6: Display elements using copy()
copy(numbers.begin(), numbers.end(), output);


The copy() algorithm reads elements from the vector and writes them to the output stream through ostream_iterator.

Internally, the output iterator uses the << operator.

Conceptually:
cout << 10 << " ";
cout << 20 << " ";
cout << 30 << " ";
cout << 40 << " ";
cout << 50 << " ";


Output:
10 20 30 40 50


Step 7: Calculate total number of elements
numbers.size()


Returns the current number of elements stored in the vector.

For our example:
Total number of elements: 5



6. How do stream iterators connect STL algorithms with streams?
This is the most important concept of this problem.

Normally, we might write:
int value;

while (cin >> value)
{
    numbers.push_back(value);
}


Here, we manually read each value and insert it into the vector.

But using stream iterators, we can achieve the same input operation through an STL algorithm:
copy(istream_iterator<int>(cin), istream_iterator<int>(), back_inserter(numbers));


Similarly, instead of manually displaying vector elements:
for (int value : numbers)
{
    cout << value << " ";
}


We can use:
copy(numbers.begin(), numbers.end(), ostream_iterator<int>(cout, " "));


The main advantage: Stream iterators allow STL algorithms to work directly with input and output streams without manually writing the reading and displaying loops.
*/