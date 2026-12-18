/*
Important iterator adapters include:
- std::reverse_iterator
- std::back_insert_iterator
- std::front_insert_iterator
- std::insert_iterator
- std::istream_iterator
- std::ostream_iterator
- std::move_iterator



C++ Iterator Adapters
An Iterator Adapter is a special type of iterator that modifies the behaviour of an existing iterator 
or provides a different way to access, insert, read, write, or move elements.

In simple words, iterator adapters make iterator operations easier and provide additional functionality.

C++ provides several important iterator adapters:
1. std::reverse_iterator
2. std::back_insert_iterator
3. std::front_insert_iterator
4. std::insert_iterator
5. std::istream_iterator
6. std::ostream_iterator
7. std::move_iterator
Let's understand each with its definition, syntax, program, and output.

1. std::reverse_iterator
Definition:
A std::reverse_iterator is an iterator adapter that allows us to traverse a container in reverse order.
Normally, iterators move from the first element to the last element using the increment operator (++).
A reverse iterator moves from the last element to the first element using the increment operator (++).

Important points:
- rbegin() returns a reverse iterator pointing to the last element.
- rend() represents the position before the first element.
- ++ moves backwards through the original container.
Syntax
std::reverse_iterator<IteratorType> rit;


Using a container:
container.rbegin();
container.rend();


Program
#include <iostream>
#include <vector>
using namespace std;
int main(){
    vector<int> numbers = {10, 20, 30, 40, 50};
    vector<int>::reverse_iterator rit;

    cout << "Elements in reverse order: ";
    for (rit = numbers.rbegin(); rit != numbers.rend(); ++rit)
    {
        cout << *rit << " ";
    }

    return 0;
}
Output
Elements in reverse order: 50 40 30 20 10


How it works:
Operation	Element accessed
rbegin()	50
++rit	    40
++rit	    30
++rit	    20
++rit	    10
rend()	    Loop stops


2. std::back_insert_iterator
Definition:
A std::back_insert_iterator is an iterator adapter that inserts new elements at the end of a container.
It uses the container's push_back() operation internally.

Instead of manually calling push_back(), we can use std::back_inserter() to insert elements through an iterator.

Important points:
- Inserts elements at the end of the container.
- Internally uses push_back().
- Commonly used with std::copy().
- Works with containers that support push_back(), such as vector and deque.
Syntax
std::back_insert_iterator<ContainerType> it(container);

Simplified syntax:
std::back_inserter(container);


Program
#include <iostream>
#include <vector>
#include <iterator>
#include <algorithm>
using namespace std;

int main(){
    vector<int> source = {10, 20, 30, 40, 50};
    vector<int> destination = {100, 200};

    back_insert_iterator<vector<int>> it(destination);
    copy(source.begin(), source.end(), it);

    cout << "Destination elements: ";
    for (int value : destination)
    {
        cout << value << " ";
    }

    return 0;
}
Output
Destination elements: 100 200 10 20 30 40 50


How it works:

Initially:
destination = {100, 200}


After copying:
destination = {100, 200, 10, 20, 30, 40, 50}


The new elements are inserted at the end.

Remember:
back_inserter(destination) is equivalent to repeatedly inserting elements using:
destination.push_back(value);



3. std::front_insert_iterator
Definition:
A std::front_insert_iterator is an iterator adapter that inserts new elements at the beginning of a container.

It uses the container's push_front() operation internally.
Every newly inserted element becomes the first element of the container.

Important points:
- Inserts elements at the beginning.
- Internally uses push_front().
- Commonly used with std::copy().
- Works with containers supporting push_front(), such as list and deque.
- Does not work with vector because vector does not provide push_front().
Syntax:
std::front_insert_iterator<ContainerType> it(container);

Simplified syntax:
std::front_inserter(container);


Program
#include <iostream>
#include <list>
#include <iterator>
#include <algorithm>
using namespace std;

int main(){
    list<int> source = {10, 20, 30, 40, 50};
    list<int> destination = {100, 200};

    front_insert_iterator<list<int>> it(destination);
    copy(source.begin(), source.end(), it);

    cout << "Destination elements: ";
    for (int value : destination)
    {
        cout << value << " ";
    }

    return 0;
}


Output
Destination elements: 50 40 30 20 10 100 200


How it works:

Initially:
destination = {100, 200}


The source elements are copied in this order:
Inserted element	Destination
10	                10 100 200
20	                20 10 100 200
30	                30 20 10 100 200
40	                40 30 20 10 100 200
50	                50 40 30 20 10 100 200

Notice that the final order is reversed because each new element is inserted at the beginning.

4. std::insert_iterator
Definition:
A std::insert_iterator is an iterator adapter that inserts new elements at a specific position 
inside a container.

Unlike back_insert_iterator and front_insert_iterator, it allows us to specify the insertion position.
It uses the container's insert() operation internally.

Important points:
- Inserts elements at a specified position.
- Uses the container's insert() operation.
- Commonly used with std::copy().
- Works with containers that support positional insertion, such as vector, list, and deque.
Syntax
std::insert_iterator<ContainerType> it(container, position);


Simplified syntax:
std::inserter(container, position);


Program
#include <iostream>
#include <vector>
#include <iterator>
#include <algorithm>
using namespace std;

int main(){
    vector<int> source = {10, 20, 30};
    vector<int> destination = {100, 200, 300};
    vector<int>::iterator position = destination.begin() + 1;

    insert_iterator<vector<int>> it(destination, position);
    copy(source.begin(), source.end(), it);

    cout << "Destination elements: ";
    for (int value : destination)
    {
        cout << value << " ";
    }

    return 0;
}
Output
Destination elements: 100 10 20 30 200 300

How it works:
Initially:
destination = {100, 200, 300}

We specify:
destination.begin() + 1

This represents the position before 200.
The source elements are inserted at that position.
Final result:
100 10 20 30 200 300


Important difference:
Iterator adapter	        Insertion position	Internal operation
back_insert_iterator	    End	                push_back()
front_insert_iterator	    Beginning	        push_front()
insert_iterator	            Specified position	insert()


5. std::istream_iterator
Definition
A std::istream_iterator is an iterator adapter that reads data from an input stream, 
such as std::cin or a file input stream.

It allows us to read input values using iterator operations rather than 
explicitly writing extraction operations for every element.

Important points:
- Reads data from an input stream.
- Uses the extraction operator (>>) internally.
- Can be used with std::copy() and other algorithms.
- A default-constructed istream_iterator represents the end-of-stream iterator.

Syntax
std::istream_iterator<DataType> it(input_stream);

For standard input:
std::istream_iterator<int> it(cin);

End iterator:
std::istream_iterator<int> end;

Program
#include <iostream>
#include <iterator>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    vector<int> numbers;

    cout << "Enter five integers: ";
    istream_iterator<int> input(cin);

    istream_iterator<int> end;
    copy(input, end, back_inserter(numbers));

    cout << "Entered elements: ";
    for (int value : numbers)
    {
        cout << value << " ";
    }

    return 0;
}


Input
10 20 30 40 50


Output
Enter five integers: 10 20 30 40 50
Entered elements: 10 20 30 40 50


How it works:
istream_iterator<int> input(cin);


Creates an input iterator that reads integer values from standard input.
istream_iterator<int> end;


Creates an end-of-stream iterator.
copy(input, end, back_inserter(numbers));

Reads available integers and inserts them into the vector until the input stream reaches 
the end or encounters invalid input.

Note: Unlike a fixed five-element input, this program continues reading until end-of-file or 
invalid input. In an interactive terminal, press Ctrl+D on Linux to signal end-of-file.



6. std::ostream_iterator
Definition:
A std::ostream_iterator is an iterator adapter that writes data to an output stream, 
such as std::cout or a file output stream.

It allows us to write elements using iterator operations.

Important points:
- Writes data to an output stream.
- Uses the insertion operator (<<) internally.
- Can be used with std::copy().
- Supports an optional delimiter between elements.
Syntax
std::ostream_iterator<DataType> it(output_stream);


With a delimiter:
std::ostream_iterator<DataType> it(output_stream, delimiter);


Program
#include <iostream>
#include <vector>
#include <iterator>
#include <algorithm>
using namespace std;

int main(){
    vector<int> numbers = {10, 20, 30, 40, 50};

    cout << "Vector elements: ";
    ostream_iterator<int> output(cout, " ");
    copy(numbers.begin(), numbers.end(), output);

    return 0;
}
Output
Vector elements: 10 20 30 40 50

How it works:
ostream_iterator<int> output(cout, " ");

- int: Data type to write.
- cout: Output stream.
- " ": Delimiter printed after each element.
copy(numbers.begin(), numbers.end(), output);

Copies each element to the output iterator, which writes it to the console.



7. std::move_iterator
Definition:
A std::move_iterator is an iterator adapter that converts normal element access into move semantics.

Normally, dereferencing an iterator provides an lvalue reference to an element.

A move iterator provides an rvalue reference when dereferenced, allowing move-enabled operations 
to transfer resources instead of copying them.

Important points:
- Supports move semantics.
- Uses std::move() behaviour internally when dereferenced.
- Can avoid unnecessary copying for movable objects.
- Useful when transferring elements between containers.
- Does not move elements merely by creating the move iterator. 
The move happens when an operation consumes the dereferenced element.

Syntax
std::move_iterator<IteratorType> it;

Using the helper function:
std::make_move_iterator(iterator);

Program
#include <iostream>
#include <vector>
#include <string>
#include <iterator>
#include <algorithm>
using namespace std;

int main(){
    vector<string> source = {"Apple", "Banana", "Orange"};
    vector<string> destination;

    destination.reserve(source.size());
    copy(make_move_iterator(source.begin()),make_move_iterator(source.end()),back_inserter(destination));

    cout << "Destination elements: ";
    for (const string& value : destination)
    {
        cout << value << " ";
    }

    cout << "\nSource elements after move: ";
    for (const string& value : source)
    {
        cout << "[" << value << "] ";
    }
    return 0;
}
Output
Destination elements: Apple Banana Orange
Source elements after move: [] [] []

How it works:
Initially:
source = {"Apple", "Banana", "Orange"}
destination = {}

We use:
make_move_iterator(source.begin())

This creates a move iterator from the normal iterator.
When copy() dereferences the move iterator, it obtains an rvalue reference to the source element.
The destination vector uses that rvalue to move-construct its strings.

After the move:
source = {"", "", ""}
destination = {"Apple", "Banana", "Orange"}

The exact state of a moved-from object is valid but unspecified. 
For these std::string objects, empty strings are the typical result, 
but C++ does not guarantee that they must be empty.

Remember the difference:
copy(source.begin(), source.end(), back_inserter(destination));

Uses normal iterator access and copies the elements.
copy(make_move_iterator(source.begin()),make_move_iterator(source.end()),back_inserter(destination));

Uses move iterator access and moves the elements when possible.


Easy way to remember
Traversal
Reverse reverse_iterator


Insertion
End: back_insert_iterator
Beginning: front_insert_iterator
Position: insert_iterator


Input / Output
Input: istream_iterator
Output: ostream_iterator


Move semantics
Move: move_iterator


Interview tip: Remember these three distinctions:
1. reverse_iterator changes the traversal direction.
2. Insertion iterators change how elements are inserted into containers.
3. Stream iterators connect containers and algorithms with input/output streams, 
   while move_iterator enables move semantics.
All seven are part of the C++ iterator library and are declared in the <iterator> header.
*/

