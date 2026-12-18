/*
Problem 2: Input Iterator — Read Data from a Stream
File: 02_Input_Iterator_Stream.cpp
Concepts: Input Iterator, std::istream_iterator, Stream Processing, Single-Pass Input.

Problem Statement
Read integers from standard input using an input iterator.

Requirements
1. Use std::istream_iterator<int> to read integers.
2. Store the values in a vector.
3. Calculate the sum of all entered integers.
4. Find the maximum value.
5. Display the entered values and their sum.
6. Demonstrate the use of std::istream_iterator with std::cin.
*/


#include <iostream>
#include <vector>
#include <iterator>
#include <algorithm>
#include <numeric>

int main() {
    std::cout << "Enter integers separated by spaces " << "(enter a non-integer to stop):\n";

    // Step 1: Create an input iterator connected to std::cin
    std::istream_iterator<int> input(std::cin);

    // Step 2: Create an end-of-stream iterator
    std::istream_iterator<int> end;

    // Step 3: Store entered integers in a vector
    std::vector<int> numbers;

    // Read integers using input iterators
    while (input != end) {
        numbers.push_back(*input);
        ++input;
    }

    // Check whether any integers were entered
    if (numbers.empty()) {
        std::cout << "\nNo integers were entered.\n";
        return 0;
    }

    // Step 4: Calculate the sum
    int sum = std::accumulate(numbers.begin(), numbers.end(), 0);

    // Step 5: Find the maximum value
    int maximum = *std::max_element(numbers.begin(), numbers.end());

    // Step 6: Display entered values
    std::cout << "\nEntered Integers: ";

    for (int number : numbers) {
        std::cout << number << " ";
    }

    std::cout << "\nSum of Integers: " << sum << std::endl;
    std::cout << "Maximum Value: " << maximum << std::endl;

    return 0;
}

/*
Sample input
Enter integers separated by spaces (enter a non-integer to stop):
10 20 30 40 50 x

Output:
Entered Integers: 10 20 30 40 50
Sum of Integers: 150
Maximum Value: 50


What is an Input Iterator?
An input iterator is an iterator used to read values from a source one at a time.

It supports:
- Reading the current value using *.
- Moving to the next value using ++.
- Comparing the iterator with an end iterator.

An important characteristic is that an input iterator provides single-pass access. 
You should not depend on going backwards or repeatedly traversing the same input stream.

Examples of input iterator use include:
- Reading integers from std::cin.
- Reading values from files.
- Processing input streams.

Understanding std::istream_iterator
std::istream_iterator is an STL iterator that reads values directly from an input stream.

Declaration:
std::istream_iterator<int> input(std::cin);

Explanation:
Part	                        Meaning
std	                            Standard C++ namespace
istream_iterator	            Input stream iterator
int	                            Data type to read
input	                        Iterator variable
std::cin	                    Standard input stream (keyboard)

When the iterator is dereferenced:
int value = *input;

It reads the current integer from the input stream.

6. Understanding the end iterator
std::istream_iterator<int> end;

This creates a default-constructed input iterator representing the end-of-stream state.

We use it in the loop:
while (input != end) {
    numbers.push_back(*input);
    ++input;
}

Let us understand the execution:
1. input != end checks whether a valid integer is available.
2. *input retrieves the current integer.
3. push_back() stores that integer in the vector.
4. ++input attempts to read the next integer.
5. When a non-integer value or end-of-file is encountered, 
the iterator reaches the end state and the loop stops.

Important: ++input does more than move a normal iterator. 
It attempts to extract the next value from the input stream.

7. Understanding sum and maximum
Calculating the sum
int sum = std::accumulate(numbers.begin(), numbers.end(), 0);

std::accumulate() adds all elements in the given range.

For our input: 10+20+30+40+50=150
The third argument, 0, is the initial value of the calculation.

Finding the maximum
int maximum = *std::max_element(numbers.begin(), numbers.end());

std::max_element() returns an iterator pointing to the largest element.
We use * to retrieve the actual value.

Q1. What is the difference between a normal vector iterator and an input iterator?
A vector iterator supports reading, writing, moving forwards and backwards, and random access. 
An input iterator is primarily designed for reading values in a single pass.

Q2. Why do we use a default-constructed istream_iterator?
It represents the end-of-stream iterator, allowing us to determine when no more 
input values are available.


Q3. Why does ++input read another value?
Because istream_iterator is connected to an input stream. 
Incrementing it extracts the next value from that stream.


Q4. Can we decrement an input iterator?
No. Input iterators do not support decrement operations.


Q5. Can we traverse the same std::cin input again using the same iterator?
No. Standard input is consumed as it is read. 
In this program, we store the values in a vector so that we can process them again.


Q6. Why do we store the values in a vector?
Because input iterators provide single-pass access. 
The vector stores the values in memory, allowing us to calculate the sum, find the maximum, 
and display the values later.


9. Important distinction: Input iterator vs. std::cin
Feature	            std::cin	                        std::istream_iterator
Type	            Input stream object	                Input iterator
Purpose	            Reads input from standard input	    Reads stream values through iterator operations
Reading syntax	    std::cin >> value	                *input
Next value	        Another >> operation	            ++input

Key takeaway: 
std::istream_iterator connects STL iterator operations with stream input. 
It allows us to read data using iterator-based techniques instead of writing explicit 
std::cin >> value statements inside the reading loop.

-----------------------------------
Why do we use x?
Your iterator is designed to read integers:
std::istream_iterator<int> input(std::cin);

When you enter:
10 20 30 40 50 x

The execution is:
1. Reads 10 → valid integer.
2. Reads 20 → valid integer.
3. Reads 30 → valid integer.
4. Reads 40 → valid integer.
5. Reads 50 → valid integer.
6. Attempts to read x → fails because x is not an integer.
7. The iterator reaches its end state, and the loop terminates.

Can we use another character instead of x?
Yes. You can use abc, stop, or any other non-integer input.

What if we don't enter x?
You can also enter integers and press Ctrl + D in your Ubuntu terminal to signal end-of-file (EOF).

For example:
10 20 30 40 50
Ctrl + D

The program then stops reading.

Important: x is not stored in the vector. Only the successfully read integers are stored.
The purpose of x is simply to demonstrate how std::istream_iterator<int> handles invalid input 
and terminates reading.
*/