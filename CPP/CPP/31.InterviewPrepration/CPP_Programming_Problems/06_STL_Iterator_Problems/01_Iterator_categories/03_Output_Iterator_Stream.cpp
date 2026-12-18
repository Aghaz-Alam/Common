/*
Problem 3: Output Iterator — Write Data to a Stream
File: 03_Output_Iterator_Stream.cpp

Concepts: Output Iterator, std::ostream_iterator, Stream Output, std::copy.

Problem Statement
Display vector elements using an output iterator.

Requirements
1. Create a vector containing integer values.
2. Use std::ostream_iterator<int> to write elements to standard output.
3. Use std::copy() to transfer the elements.
4. Display a separator between elements.
5. Compare normal iterator-based printing with output iterator-based printing.
*/

#include <iostream>
#include <vector>
#include <iterator>
#include <algorithm>

int main() {

    // Step 1: Create a vector containing integer values
    std::vector<int> numbers = {10, 20, 30, 40, 50};

    // Normal iterator-based printing
    std::cout << "Printing Using Normal Iterators:\n";

    for (std::vector<int>::iterator it = numbers.begin();
         it != numbers.end(); ++it) {

        std::cout << *it << " ";
    }

    // Output iterator-based printing
    std::cout << "\n\nPrinting Using Output Iterator:\n";

    // Step 2: Create an output iterator connected to std::cout
    std::ostream_iterator<int> output(std::cout, " ");

    // Step 3: Use std::copy() to transfer elements
    std::copy(numbers.begin(), numbers.end(), output);

    std::cout << "\n";

    return 0;
}
/*
Expected output
Printing Using Normal Iterators:
10 20 30 40 50

Printing Using Output Iterator:
10 20 30 40 50

-----------------------------------
What is an Output Iterator?
An output iterator is an iterator used to write or store values into a destination.
It supports:
- Assigning a value using *.
- Moving to the next output position using ++.

Examples of output iterator use include:
- Writing values to std::cout.
- Writing data to files.
- Copying values into an output destination.
Unlike input iterators, output iterators are primarily designed for writing rather than reading.

-----------------------------------
Understanding std::ostream_iterator
std::ostream_iterator is an STL output iterator that writes values directly to an output stream.

Declaration:
std::ostream_iterator<int> output(std::cout, " ");

Explanation:
Part	                    Meaning
std	                        Standard C++ namespace
ostream_iterator	        Output stream iterator
int	                        Data type to write
output	                    Iterator variable
std::cout	                Standard output stream
" "	                        Separator printed after each value

Here, the space is the separator between consecutive elements.

For example:
std::ostream_iterator<int> output(std::cout, ", ");

This would produce:
10, 20, 30, 40, 50,

Notice that the separator is also printed after the last element.

-----------------------------------
Understanding std::copy()
The most important statement in this program is:
std::copy(numbers.begin(), numbers.end(), output);

The general syntax is:
std::copy(source_begin, source_end, destination);

Argument	            Explanation
numbers.begin()	        Points to the first vector element.
numbers.end()	        Points just after the last vector element.
output	                Destination output iterator.

-----------------------------------
How does it work?
Conceptually, std::copy() performs operations similar to:
*output = 10;
++output;

*output = 20;
++output;

*output = 30;
++output;

It continues until all elements have been written.

With std::ostream_iterator, assigning a value to the dereferenced iterator 
writes that value to the output stream. 
Incrementing it prepares it for the next output operation.

-----------------------------------
Normal iterator vs. output iterator
Normal iterator-based printing:
for (std::vector<int>::iterator it = numbers.begin();
     it != numbers.end(); ++it) {

    std::cout << *it << " ";
}


Here:
- We manually create an iterator.
- We check the end condition.
- We dereference the iterator.
- We print each element.
- We increment the iterator.

Output iterator-based printing:
std::ostream_iterator<int> output(std::cout, " ");
std::copy(numbers.begin(), numbers.end(), output);

Here:
- We create an output iterator.
- std::copy() handles traversal.
- The output iterator writes each value to std::cout.

-----------------------------------
Comparison
Feature	                Normal iterator	                Output iterator
Purpose	                Traverse and access elements	Write values to a destination
Reading elements	    Yes, with *it	                Not its intended purpose
Writing elements	    Depends on iterator type	    Yes
Increment	            Manually performed in loop	    Handled by std::copy()
Printing	            Explicit std::cout	            Writes through output stream
Code	                More manual	                    More concise

----------------------------------
Q1. What is std::ostream_iterator?
It is an output iterator that writes values to an output stream such as 
std::cout or an output file stream.


Q2. Why do we use std::copy()?
It copies elements from a source range to a destination. 
Here, the destination is an output iterator connected to std::cout.


Q3. Does std::copy() always copy elements into another container?
No. It writes elements to any suitable output destination, including streams.


Q4. What is the purpose of the separator in ostream_iterator?
It specifies the text written after every output value.


Q5. Can we use std::ostream_iterator to read data?
No. It is an output iterator, designed for writing data.


Q6. Does std::copy() modify the original vector?
No. In this program, it only reads the vector elements and writes them to standard output.

-----------------------------------
Key takeaway
Remember these three iterator types:
Iterator	            Purpose	            Example
Input Iterator	        Read data	        std::istream_iterator<int>
Output Iterator	        Write data	        std::ostream_iterator<int>
Forward Iterator	    Traverse forwards	std::forward_list<int>::iterator

- istream_iterator reads from a stream.
- ostream_iterator writes to a stream.
- std::copy() transfers elements from a source range to a destination.

Interview point: 
std::ostream_iterator is an output iterator adapter that connects STL algorithms 
with output streams.
*/