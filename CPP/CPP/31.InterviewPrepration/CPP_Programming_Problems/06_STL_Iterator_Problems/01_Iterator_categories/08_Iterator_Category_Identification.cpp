/*
Problem 8: Iterator Category Identification
File: 08_Iterator_Category_Identification.cpp

Concepts: std::iterator_traits, Iterator Tags, iterator_category, Type Traits.

Problem Statement
Create a program that identifies the iterator category of different STL containers.

Requirements
1. Create vectors, lists, forward lists, and sets.
2. Retrieve their iterator types using decltype.
3. Use std::iterator_traits to identify iterator categories.
4. Display the category information.
5. Compare the iterator categories of each container.
6. Demonstrate how iterator traits provide information about iterator types.
*/
#include <iostream>
#include <vector>
#include <list>
#include <forward_list>
#include <set>
#include <iterator>
#include <type_traits>
#include <string>

// Function to identify iterator category
template <typename Iterator>
void identifyIteratorCategory(const std::string& containerName) {
    // Retrieve iterator category using iterator_traits
    using Category = typename std::iterator_traits<Iterator>::iterator_category;

    std::cout << "\nContainer: " << containerName << '\n';

    if constexpr (std::is_same<Category, std::input_iterator_tag>::value) {
        std::cout << "Iterator Category: Input Iterator\n";

    }
    else if constexpr (std::is_same<Category, std::output_iterator_tag>::value) {
        std::cout << "Iterator Category: Output Iterator\n";

    }
    else if constexpr (std::is_same<Category, std::forward_iterator_tag>::value) {
        std::cout << "Iterator Category: Forward Iterator\n";

    }
    else if constexpr (std::is_same<Category, std::bidirectional_iterator_tag>::value) {
        std::cout << "Iterator Category: Bidirectional Iterator\n";

    }
    else if constexpr (std::is_same<Category, std::random_access_iterator_tag>::value) {
        std::cout << "Iterator Category: Random Access Iterator\n";

    }
    else {
        std::cout << "Iterator Category: Unknown\n";
    }
}

int main() {
    // Step 1: Create different STL containers
    std::vector<int> numbers = {10, 20, 30, 40, 50};
    std::list<int> listNumbers = {10, 20, 30, 40, 50};
    std::forward_list<int> forwardNumbers = {10, 20, 30, 40, 50};
    std::set<int> setNumbers = {10, 20, 30, 40, 50};

    std::cout << "===== ITERATOR CATEGORY IDENTIFICATION =====\n";
    // Step 2: Retrieve iterator types using decltype
    using VectorIterator = decltype(numbers.begin());
    using ListIterator = decltype(listNumbers.begin());
    using ForwardListIterator = decltype(forwardNumbers.begin());
    using SetIterator = decltype(setNumbers.begin());

    // Step 3: Identify iterator categories
    identifyIteratorCategory<VectorIterator>("std::vector");
    identifyIteratorCategory<ListIterator>("std::list");
    identifyIteratorCategory<ForwardListIterator>("std::forward_list");
    identifyIteratorCategory<SetIterator>("std::set");
   return 0;
}
/*
Compilation: This example uses if constexpr, so compile using C++17 or later.
g++ -std=c++17 08_Iterator_Category_Identification.cpp -o IteratorCategory
./IteratorCategory


Expected output
===== ITERATOR CATEGORY IDENTIFICATION =====

Container: std::vector
Iterator Category: Random Access Iterator

Container: std::list
Iterator Category: Bidirectional Iterator

Container: std::forward_list
Iterator Category: Forward Iterator

Container: std::set
Iterator Category: Bidirectional Iterator


---------------------
What is std::iterator_traits?
std::iterator_traits is a C++ type-traits utility that provides information about an iterator type.

It can provide five important type definitions:
Member type	            Purpose
value_type	            Type of element accessed by the iterator.
difference_type	        Type used to represent the distance between iterators.
pointer	                Pointer type associated with the iterator.
reference	            Reference type associated with the iterator.
iterator_category	    Identifies the iterator's traversal category.

For example:
std::vector<int>::iterator it;

using Category = std::iterator_traits<decltype(it)>::iterator_category;

Here, Category identifies the iterator category associated with the vector iterator.

----------------------
Understanding decltype
decltype is used to determine the type of an expression at compile time.

Example:
std::vector<int> numbers = {10, 20, 30};
using Iterator = decltype(numbers.begin());

Here:
1. numbers.begin() returns a vector iterator.
2. decltype identifies the type returned by that expression.
3. Iterator becomes an alias for that iterator type.

This is useful because we do not need to manually write:
std::vector<int>::iterator

We can obtain the type directly from the expression.

-----------------------------
Understanding std::iterator_traits with decltype
Consider:
using VectorIterator = decltype(numbers.begin());

using Category = typename std::iterator_traits<VectorIterator>::iterator_category;

Let's break it down:
Expression	                Explanation
numbers.begin()	            Returns an iterator to the first element.
decltype(...)	            Determines the iterator type.
VectorIterator	            Stores the iterator type as an alias.
std::iterator_traits	    Retrieves information about the iterator.
iterator_category	        Retrieves its category tag.

Why do we use typename?
Because iterator_category is a dependent type inside the template-related expression. 
The typename keyword tells the compiler to interpret it as a type.

---------------------------
Understanding iterator tags
C++ provides tag types to identify iterator categories.

These are empty types used to represent iterator capabilities.
Iterator tag	                    Represents	            Example
std::input_iterator_tag	            Input Iterator	        istream_iterator
std::output_iterator_tag	        Output Iterator	        ostream_iterator
std::forward_iterator_tag	        Forward Iterator	    forward_list
std::bidirectional_iterator_tag	    Bidirectional Iterator	list, set
std::random_access_iterator_tag	    Random Access Iterator	vector, deque

The program compares the retrieved category type against these tag types using std::is_same.

-----------
Understanding std::is_same
std::is_same is a type trait that checks whether two types are exactly the same.

Example:
std::is_same<int, int>::value

Result:
true

Another example:
std::is_same<int, double>::value

Result:
false

In our program:
std::is_same<Category,
std::random_access_iterator_tag>::value

This checks whether the iterator category is exactly std::random_access_iterator_tag.

Why use if constexpr?
if constexpr evaluates the condition at compile time. 
Only the matching branch is instantiated for the particular iterator type.

It is available from C++17.

------------------------
Comparison of iterator categories
Container	        Iterator category	Supports ++	    Supports --	    Random access
std::vector	        Random Access	    Yes	            Yes	            Yes
std::list	        Bidirectional	    Yes	            Yes	            No
std::forward_list	Forward	            Yes	            No	            No
std::set	        Bidirectional	    Yes	            Yes	            No

Notice that std::set provides bidirectional iterators, even though its elements are maintained in sorted order.
9. Important interview questions
Q1. What is std::iterator_traits?

It is a utility that provides information about iterator types, including their value type, difference type, reference type, pointer type, and iterator category.

Q2. What is the purpose of iterator_category?

It identifies the iterator category and its supported traversal capabilities.

Q3. Why do we use decltype?

To obtain the type of an expression at compile time without manually specifying the type.

Q4. What is the difference between decltype and std::iterator_traits?
- decltype determines the type of an expression.
- std::iterator_traits retrieves associated type information from an iterator type.
Q5. Why does std::set have a bidirectional iterator?

Because its iterators support forward and backward traversal, but not random access.

Q6. Can we use std::iterator_traits with a pointer?

Yes. Raw pointers also have iterator traits.

For example:
int numbers[] = {10, 20, 30};

using Category =
    std::iterator_traits<int*>::iterator_category;


The category is std::random_access_iterator_tag.
10. Important C++20 note
C++20 introduced iterator concepts, which provide a more modern way to check iterator capabilities.

For example:
#include <iterator>
#include <vector>
#include <iostream>

int main() {

    std::vector<int> numbers = {10, 20, 30};

    using Iterator = decltype(numbers.begin());

    std::cout << std::boolalpha;

    std::cout << std::random_access_iterator<Iterator>;
}


Compile using:
g++ -std=c++20 iterator.cpp -o iterator


Output:
true


Unlike traditional iterator tags, C++20 iterator concepts can check whether an iterator satisfies a set of required operations and semantic requirements.

Key takeaway for interviews:

Remember the difference:
- decltype → Identifies an expression's type.
- std::iterator_traits → Retrieves information about an iterator type.
- iterator_category → Identifies the iterator category.
- std::is_same → Compares two types.
- if constexpr → Selects a branch at compile time.
One important technical note: The five traditional iterator categories are being demonstrated here. C++20 additionally introduces the contiguous iterator category, which is relevant to containers such as std::vector
*/