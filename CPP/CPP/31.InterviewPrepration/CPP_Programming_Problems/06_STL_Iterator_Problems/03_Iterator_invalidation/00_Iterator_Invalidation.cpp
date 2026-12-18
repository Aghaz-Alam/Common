/*
Important iterator invalidation reference
This is particularly important for interview explanations.
Container	                    Operation	                    Iterator behavior
vector	                        Reallocation	                All iterators invalidated
vector	                        Insert without reallocation	    Iterators at and after insertion invalidated
vector	                        Erase	                        Iterators at and after erased position invalidated
list	                        Insert	                        Existing iterators remain valid
list	                        Erase	                        Only iterators to erased elements invalidated
map / set	                    Insert	                        Existing iterators remain valid
map / set	                    Erase	                        Only iterators to erased elements invalidated
unordered_map / unordered_set	Rehash	                        All iterators invalidated
unordered_map / unordered_set	Erase	                        Only iterators to erased elements invalidated
deque	                        Insert at either end	        All iterators invalidated; references remain valid
deque	                        Erase in middle	                All iterators and references invalidated

Note: Container invalidation rules depend on the exact operation. In particular, deque has additional rules for erasing at its ends.
*/

/*
1. Definition: What is Iterator Invalidation?
Iterator invalidation occurs when an iterator that previously pointed to an element of a container 
becomes invalid because the container has been modified.

In simple words:
An iterator stores a position in a container. 
When we insert, erase, or modify elements, the container may change its internal memory organization. 
As a result, some previously created iterators may no longer point to valid elements.

Example:
vector<int> numbers = {10, 20, 30, 40, 50};
vector<int>::iterator it = numbers.begin() + 2;

Here, it points to 30.

If a vector operation invalidates it, we must not use that iterator again.
numbers.push_back(60); // May cause reallocation

// Do not use it if reallocation occurred.
// cout << *it;  // Undefined behavior if invalidated

Important: 
Never dereference, increment, or otherwise use an invalidated iterator. 
Doing so can cause undefined behavior.


2. Why does iterator invalidation happen?
Different containers store their elements differently.
- vector stores elements in contiguous memory. Reallocation can move all elements to a new memory location.
- list stores elements in separate nodes connected through links.
- map and set use tree-based structures.
- unordered_map and unordered_set use hash tables.
- deque stores elements in multiple memory blocks.
Because of these internal differences, iterator invalidation rules differ between containers.

3. Vector Iterator Invalidation
A std::vector is a dynamic array that stores elements in contiguous memory.

It can automatically increase its capacity when more elements are inserted.

There are three important invalidation scenarios.
Scenario 1: Vector Reallocation
Definition
Reallocation occurs when a vector does not have enough capacity to accommodate newly inserted elements.

The vector allocates a new memory block and transfers its existing elements into the new memory block.

As a result, all existing iterators, pointers, and references to its elements are invalidated.
Syntax
vector<int> numbers;

numbers.reserve(2);

numbers.push_back(10);
numbers.push_back(20);

vector<int>::iterator it = numbers.begin();

numbers.push_back(30); // May cause reallocation


Complete program

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<int> numbers;

    // Reserve capacity for two elements
    numbers.reserve(2);

    numbers.push_back(10);
    numbers.push_back(20);

    // Create iterator
    vector<int>::iterator it = numbers.begin();

    cout << "Before reallocation:" << endl;

    cout << "Iterator value: " << *it << endl;
    cout << "Size: " << numbers.size() << endl;
    cout << "Capacity: " << numbers.capacity() << endl;

    // Insert third element
    numbers.push_back(30);

    cout << "\nAfter insertion:" << endl;

    cout << "Size: " << numbers.size() << endl;
    cout << "Capacity: " << numbers.capacity() << endl;

    // Previous iterator is invalidated if reallocation occurred.
    // Do not dereference it.

    cout << "New vector elements: ";

    for (int value : numbers)
    {
        cout << value << " ";
    }

    return 0;
}



Output
A typical output:
Before reallocation:
Iterator value: 10
Size: 2
Capacity: 2

After insertion:
Size: 3
Capacity: 4
New vector elements: 10 20 30


Explanation
Initially:
Vector = {10, 20}
Size = 2
Capacity = 2


We create an iterator:
vector<int>::iterator it = numbers.begin();


It points to 10.

Next:
numbers.push_back(30);


The vector has no remaining capacity, so it reallocates memory.
Before reallocation
10

20


Capacity = 2

After reallocation
10

20

30


New memory allocation. Capacity is at least 3.
All previous iterators invalidated

Remember: When vector reallocation occurs, all existing iterators, pointers and references are invalidated.

Scenario 2: Vector Insert Without Reallocation
Definition
When an element is inserted into a vector without causing reallocation:
- Iterators before the insertion position remain valid.
- Iterators at and after the insertion position are invalidated.
- References and pointers at and after the insertion position are also invalidated.
Syntax
vector<int> numbers = {10, 20, 30, 40};

numbers.reserve(10);

numbers.insert(numbers.begin() + 2, 99);


Complete program

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<int> numbers = {10, 20, 30, 40};

    // Reserve extra capacity to avoid reallocation
    numbers.reserve(10);

    // Iterator before insertion position
    vector<int>::iterator before = numbers.begin();

    // Iterator at insertion position
    vector<int>::iterator at = numbers.begin() + 2;

    cout << "Before insertion:" << endl;

    cout << "Before iterator: " << *before << endl;
    cout << "At iterator: " << *at << endl;

    // Insert 99 before 30
    numbers.insert(numbers.begin() + 2, 99);

    cout << "\nAfter insertion:" << endl;

    cout << "Before iterator: " << *before << endl;

    // 'at' is invalidated. Do not use it.

    cout << "Vector elements: ";

    for (int value : numbers)
    {
        cout << value << " ";
    }

    return 0;
}



Output
Before insertion:
Before iterator: 10
At iterator: 30

After insertion:
Before iterator: 10
Vector elements: 10 20 99 30 40


Explanation
Initially:
10  20  30  40


Insertion position:
numbers.begin() + 2


We insert 99 before 30.

Final vector:
10  20  99  30  40


Iterator position	Status after insertion
Before insertion (10)	Valid
At insertion (30)	Invalidated
After insertion (40)	Invalidated

Remember: Without reallocation, vector insertion invalidates iterators at and after the insertion position.

Scenario 3: Vector Erase
Definition
When an element is erased from a vector, all iterators, pointers and references at or after the erased position are invalidated.

Iterators before the erased position remain valid.
Syntax
numbers.erase(numbers.begin() + 2);


Complete program

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<int> numbers = {10, 20, 30, 40, 50};

    // Iterator before erased position
    vector<int>::iterator before = numbers.begin();

    // Iterator at erased position
    vector<int>::iterator erased = numbers.begin() + 2;

    cout << "Before erase:" << endl;

    cout << "Before iterator: " << *before << endl;
    cout << "Erased iterator: " << *erased << endl;

    // Erase element 30
    numbers.erase(numbers.begin() + 2);

    cout << "\nAfter erase:" << endl;

    cout << "Before iterator: " << *before << endl;

    // 'erased' is invalidated. Do not use it.

    cout << "Vector elements: ";

    for (int value : numbers)
    {
        cout << value << " ";
    }

    return 0;
}



Output
Before erase:
Before iterator: 10
Erased iterator: 30

After erase:
Before iterator: 10
Vector elements: 10 20 40 50


Explanation
Initially:
10  20  30  40  50


We erase 30:
numbers.erase(numbers.begin() + 2);


Final vector:
10  20  40  50


Iterator position	Status after erase
Before erased element (10)	Valid
Erased element (30)	Invalidated
After erased element (40, 50)	Invalidated

Remember: Vector erase invalidates iterators at and after the erased position.

4. List Iterator Invalidation
A std::list is a doubly linked list.

Each element is stored in a separate node, and nodes are connected using pointers.

Unlike a vector, inserting or removing one node does not require shifting all other elements.
Scenario 4: List Insert
Definition
When an element is inserted into a list, all existing iterators and references remain valid.

Insertion does not invalidate existing iterators.
Syntax
list<int> numbers = {10, 20, 30};

numbers.insert(numbers.begin() + 1, 99);


Note: Unlike vector, std::list iterators do not support + 1. Use std::next() to advance a list iterator.
Complete program

#include <iostream>
#include <list>
#include <iterator>
using namespace std;

int main()
{
    list<int> numbers = {10, 20, 30, 40};

    // Create iterator pointing to 20
    list<int>::iterator it = next(numbers.begin());

    cout << "Before insertion: " << *it << endl;

    // Insert 99 before 30
    numbers.insert(next(numbers.begin(), 2), 99);

    cout << "\nAfter insertion:" << endl;

    // Existing iterator remains valid
    cout << "Iterator value: " << *it << endl;

    cout << "List elements: ";

    for (int value : numbers)
    {
        cout << value << " ";
    }

    return 0;
}



Output
Before insertion: 20

After insertion:
Iterator value: 20
List elements: 10 20 99 30 40


Explanation
Initially:
10 <-> 20 <-> 30 <-> 40


The iterator points to 20.

We insert 99 before 30.
10 <-> 20 <-> 99 <-> 30 <-> 40


The iterator still points to 20.
Existing iterators remain valid

Scenario 5: List Erase
Definition
When an element is erased from a list, only the iterator and references pointing to the erased element are invalidated.

All other existing iterators remain valid.
Syntax
numbers.erase(iterator);


Complete program

#include <iostream>
#include <list>
#include <iterator>
using namespace std;

int main()
{
    list<int> numbers = {10, 20, 30, 40, 50};

    // Iterator pointing to 20
    list<int>::iterator it1 = next(numbers.begin());

    // Iterator pointing to 30
    list<int>::iterator it2 = next(numbers.begin(), 2);

    cout << "Before erase:" << endl;

    cout << "Iterator 1: " << *it1 << endl;
    cout << "Iterator 2: " << *it2 << endl;

    // Erase element 30
    numbers.erase(it2);

    cout << "\nAfter erase:" << endl;

    // Iterator to 20 remains valid
    cout << "Iterator 1: " << *it1 << endl;

    // Do not use it2 because it was invalidated.

    cout << "List elements: ";

    for (int value : numbers)
    {
        cout << value << " ";
    }

    return 0;
}



Output
Before erase:
Iterator 1: 20
Iterator 2: 30

After erase:
Iterator 1: 20
List elements: 10 20 40 50


Explanation
Initially:
10 <-> 20 <-> 30 <-> 40 <-> 50


We erase the node containing 30.

Final list:
10 <-> 20 <-> 40 <-> 50


Iterator	Status
Iterator pointing to 20	Valid
Iterator pointing to 30	Invalidated
Iterator pointing to 40	Valid
Iterator pointing to 50	Valid

Remember: List erase invalidates only iterators and references to erased elements.

5. Map and Set Iterator Invalidation
std::map and std::set are associative containers generally implemented using balanced binary search trees.

Insertion and erasure do not invalidate iterators to other elements.
Scenario 6: Map and Set Insert
Definition
When an element is inserted into a map or set, all existing iterators remain valid.

The container may reorganize its internal tree structure, but existing iterators continue to refer to their original elements.
Syntax
map<int, string> numbers;

numbers.insert({1, "Apple"});


For set:
set<int> numbers;

numbers.insert(10);


Complete program

#include <iostream>
#include <map>
#include <set>
#include <string>
using namespace std;

int main()
{
    // Map example
    map<int, string> fruits;

    fruits.insert({1, "Apple"});
    fruits.insert({2, "Banana"});

    map<int, string>::iterator mapIt = fruits.find(1);

    cout << "Map iterator before insertion: "
         << mapIt->second << endl;

    fruits.insert({3, "Orange"});

    cout << "Map iterator after insertion: "
         << mapIt->second << endl;

    // Set example
    set<int> numbers = {10, 20, 30};

    set<int>::iterator setIt = numbers.find(20);

    cout << "\nSet iterator before insertion: "
         << *setIt << endl;

    numbers.insert(40);

    cout << "Set iterator after insertion: "
         << *setIt << endl;

    return 0;
}



Output
Map iterator before insertion: Apple
Map iterator after insertion: Apple

Set iterator before insertion: 20
Set iterator after insertion: 20


Explanation
We create iterators pointing to existing elements.

Then we insert additional elements.

The existing iterators remain valid and continue pointing to their original elements.
Existing iterators remain valid

Scenario 7: Map and Set Erase
Definition
When an element is erased from a map or set, only the iterator and references pointing to that erased element are invalidated.

All other existing iterators remain valid.
Syntax
numbers.erase(iterator);


Complete program

#include <iostream>
#include <map>
#include <set>
#include <string>
using namespace std;

int main()
{
    // Map example
    map<int, string> fruits = {
        {1, "Apple"},
        {2, "Banana"},
        {3, "Orange"}
    };

    map<int, string>::iterator mapIt1 = fruits.find(1);
    map<int, string>::iterator mapIt2 = fruits.find(2);

    // Erase Banana
    fruits.erase(mapIt2);

    cout << "Map iterator after erase: "
         << mapIt1->second << endl;

    // Do not use mapIt2: it is invalidated.

    // Set example
    set<int> numbers = {10, 20, 30, 40};

    set<int>::iterator setIt1 = numbers.find(10);
    set<int>::iterator setIt2 = numbers.find(20);

    // Erase 20
    numbers.erase(setIt2);

    cout << "Set iterator after erase: "
         << *setIt1 << endl;

    // Do not use setIt2: it is invalidated.

    return 0;
}



Output
Map iterator after erase: Apple
Set iterator after erase: 10


Explanation
In the map, we erase Banana.

In the set, we erase 20.

Other iterators remain valid.

Remember: Map and set insertion preserves existing iterators. Erasure invalidates only iterators to erased elements.

6. Unordered Map and Unordered Set Iterator Invalidation
std::unordered_map and std::unordered_set are associative containers that use hash tables.

They store elements in buckets based on hash values.

There are two important invalidation scenarios.
Scenario 8: Unordered Map and Unordered Set Rehash
Definition
Rehashing occurs when an unordered container changes its bucket organization, usually because it needs more buckets to accommodate elements while maintaining its load-factor requirements.

During rehashing:
- All existing iterators are invalidated.
- References to existing elements remain valid.
- Pointers to existing elements remain valid.
Syntax
unordered_map<int, string> fruits;

fruits.rehash(100);


For unordered set:
unordered_set<int> numbers;

numbers.rehash(100);


Complete program

#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <string>
using namespace std;

int main()
{
    // Unordered map example
    unordered_map<int, string> fruits;

    fruits.max_load_factor(0.5);

    fruits.insert({1, "Apple"});
    fruits.insert({2, "Banana"});

    // Save a pointer to an existing element
    string* ptr = &fruits.find(1)->second;

    cout << "Before rehash:" << endl;

    cout << "Element: " << *ptr << endl;
    cout << "Bucket count: "
         << fruits.bucket_count() << endl;

    // Force rehash
    fruits.rehash(100);

    cout << "\nAfter rehash:" << endl;

    cout << "Element using pointer: "
         << *ptr << endl;

    cout << "Bucket count: "
         << fruits.bucket_count() << endl;

    // Existing iterators would be invalidated.
    // Do not use an iterator created before rehash.

    // Unordered set example
    unordered_set<int> numbers = {10, 20, 30};

    int* setPtr = const_cast<int*>(&(*numbers.find(20)));

    cout << "\nSet element before rehash: "
         << *setPtr << endl;

    numbers.rehash(100);

    cout << "Set element after rehash: "
         << *setPtr << endl;

    return 0;
}



Output
The exact bucket counts are implementation-dependent.
Before rehash:
Element: Apple
Bucket count: ...

After rehash:
Element using pointer: Apple
Bucket count: ...

Set element before rehash: 20
Set element after rehash: 20


Explanation
We create a pointer to the existing map element:
string* ptr = &fruits.find(1)->second;


Next:
fruits.rehash(100);


This requests a reorganization with at least 100 buckets.

After rehashing:
- Existing iterators are invalidated.
- The pointer to the existing string remains valid.
- The referenced string remains accessible.
The same pointer-stability rule applies to elements of unordered_set, even though its iterators provide const access to elements.
All existing iterators invalidated by rehash
Important: We deliberately use a pointer to demonstrate that references and pointers survive rehashing. We do not dereference any iterator created before rehashing.

Scenario 9: Unordered Map and Unordered Set Erase
Definition
When an element is erased from an unordered container, only the iterator and references to the erased element are invalidated.

Other existing iterators, references and pointers remain valid, provided no separate operation such as rehashing occurs.
Syntax
numbers.erase(iterator);


Complete program

#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <string>
using namespace std;

int main()
{
    // Unordered map example
    unordered_map<int, string> fruits = {
        {1, "Apple"},
        {2, "Banana"},
        {3, "Orange"}
    };

    auto mapIt1 = fruits.find(1);
    auto mapIt2 = fruits.find(2);

    // Erase Banana
    fruits.erase(mapIt2);

    cout << "Map iterator after erase: "
         << mapIt1->second << endl;

    // Do not use mapIt2: it is invalidated.

    // Unordered set example
    unordered_set<int> numbers = {10, 20, 30, 40};

    auto setIt1 = numbers.find(10);
    auto setIt2 = numbers.find(20);

    // Erase 20
    numbers.erase(setIt2);

    cout << "Set iterator after erase: "
         << *setIt1 << endl;

    // Do not use setIt2: it is invalidated.

    return 0;
}



Output
Map iterator after erase: Apple
Set iterator after erase: 10


Explanation
For the unordered map:
fruits.erase(mapIt2);


Only the iterator pointing to Banana becomes invalid.

The iterator pointing to Apple remains valid.

For the unordered set:
numbers.erase(setIt2);


Only the iterator pointing to 20 becomes invalid.

The iterator pointing to 10 remains valid.

Remember: Unordered container erase invalidates only iterators and references to erased elements. Erasure by itself does not invalidate all the other iterators.

7. Deque Iterator Invalidation
std::deque stands for Double-Ended Queue.

It allows insertion and removal of elements at both the beginning and the end.

Unlike a vector, a deque does not require all elements to be stored in one contiguous memory block.

There are two important scenarios in your reference.
Scenario 10: Deque Insert at Either End
Definition
When an element is inserted at either the beginning or the end of a deque:
- All existing iterators are invalidated.
- References to existing elements remain valid.
- Pointers to existing elements also remain valid.
Syntax
deque<int> numbers = {10, 20, 30};

numbers.push_front(5);

numbers.push_back(40);


Complete program

#include <iostream>
#include <deque>
using namespace std;

int main()
{
    deque<int> numbers = {10, 20, 30};

    // Create a reference to an existing element
    int& ref = numbers[1];

    cout << "Before insertion:" << endl;

    cout << "Reference value: " << ref << endl;

    // Insert at the front
    numbers.push_front(5);

    cout << "\nAfter front insertion:" << endl;

    cout << "Reference value: " << ref << endl;

    // Insert at the back
    numbers.push_back(40);

    cout << "\nAfter back insertion:" << endl;

    cout << "Reference value: " << ref << endl;

    cout << "Deque elements: ";

    for (int value : numbers)
    {
        cout << value << " ";
    }

    return 0;
}



Output
Before insertion:
Reference value: 20

After front insertion:
Reference value: 20

After back insertion:
Reference value: 20

Deque elements: 5 10 20 30 40


Explanation
Initially:
10  20  30


We create a reference:
int& ref = numbers[1];


It refers to the element 20.

Next:
numbers.push_front(5);


The deque becomes:
5  10  20  30


Then:
numbers.push_back(40);


The deque becomes:
5  10  20  30  40


The reference still refers to 20.

However, all iterators created before either end insertion are invalidated, even though references remain valid.
All existing iterators invalidated

Scenario 11: Deque Erase in the Middle
Definition
When an element is erased from the middle of a deque:
- All existing iterators are invalidated.
- All existing references to elements are invalidated.
- Pointers to existing elements are also invalidated.
This is different from vector erasure, where iterators and references before the erased position remain valid.
Syntax
numbers.erase(numbers.begin() + 2);


Complete program

#include <iostream>
#include <deque>
using namespace std;

int main()
{
    deque<int> numbers = {10, 20, 30, 40, 50};

    // Create iterator before erase
    deque<int>::iterator it = numbers.begin();

    cout << "Before erase:" << endl;

    cout << "Iterator value: " << *it << endl;

    // Erase middle element 30
    numbers.erase(numbers.begin() + 2);

    cout << "\nAfter erase:" << endl;

    // Do not use the old iterator.
    // It has been invalidated.

    cout << "Deque elements: ";

    for (int value : numbers)
    {
        cout << value << " ";
    }

    return 0;
}



Output
Before erase:
Iterator value: 10

After erase:
Deque elements: 10 20 40 50


Explanation
Initially:
10  20  30  40  50


We erase the middle element:
numbers.erase(numbers.begin() + 2);


Final deque:
10  20  40  50


Unlike vector erasure, even the iterator pointing to 10 is invalidated.

Remember: Deque middle erasure invalidates all iterators, references and pointers to its elements.

8. Important Additional Deque Rule: Erase at Either End
Your reference mentions that deque has additional rules for erasing at its ends. This is important for interviews.
Definition
When elements are erased from either end of a deque:
- Only iterators and references to erased elements are invalidated.
- Iterators and references to the remaining elements stay valid.
This differs from erasing an element in the middle.
Syntax
numbers.pop_front();

numbers.pop_back();


Complete program

#include <iostream>
#include <deque>
using namespace std;

int main()
{
    deque<int> numbers = {10, 20, 30, 40, 50};

    // Iterator pointing to 30
    deque<int>::iterator it = numbers.begin() + 2;

    cout << "Before erase:" << endl;

    cout << "Iterator value: " << *it << endl;

    // Erase first element
    numbers.pop_front();

    cout << "\nAfter front erase:" << endl;

    // Iterator to 30 remains valid
    cout << "Iterator value: " << *it << endl;

    // Erase last element
    numbers.pop_back();

    cout << "\nAfter back erase:" << endl;

    // Iterator to 30 remains valid
    cout << "Iterator value: " << *it << endl;

    cout << "Deque elements: ";

    for (int value : numbers)
    {
        cout << value << " ";
    }

    return 0;
}



Output
Before erase:
Iterator value: 30

After front erase:
Iterator value: 30

After back erase:
Iterator value: 30

Deque elements: 20 30 40


Explanation
Initially:
10  20  30  40  50


Our iterator points to 30.

First:
numbers.pop_front();


Result:
20  30  40  50


The iterator pointing to 30 remains valid.

Next:
numbers.pop_back();


Result:
20  30  40


The iterator pointing to 30 still remains valid.

Remember: Deque erasure at either end preserves iterators and references to remaining elements. Middle erasure invalidates all iterators and references.

9. Complete Iterator Invalidation Comparison
This is the consolidated reference you should memorize for C++ interviews.
Container	Operation	Iterator invalidation
vector	Reallocation	All iterators invalidated
vector	Insert without reallocation	At and after insertion position
vector	Erase	At and after erased position
list	Insert	No existing iterators invalidated
list	Erase	Only erased-element iterators
map / set	Insert	No existing iterators invalidated
map / set	Erase	Only erased-element iterators
unordered_map / unordered_set	Rehash	All iterators invalidated
unordered_map / unordered_set	Erase	Only erased-element iterators
deque	Insert at either end	All iterators invalidated
deque	Erase in middle	All iterators invalidated
deque	Erase at either end	Only erased-element iterators

10. Iterator vs Reference vs Pointer Invalidation
One additional interview point: iterator invalidation and reference invalidation are not always the same.
Container operation	Iterators	References and pointers
Vector reallocation	All invalidated	All invalidated
Vector insert without reallocation	At and after insertion	At and after insertion
Vector erase	At and after erase	At and after erase
List insertion	Remain valid	Remain valid
List erasure	Erased elements only	Erased elements only
Map/set insertion	Remain valid	Remain valid
Map/set erasure	Erased elements only	Erased elements only
Unordered rehash	All invalidated	Remain valid
Unordered erasure	Erased elements only	Erased elements only
Deque insertion at either end	All invalidated	Remain valid
Deque middle erasure	All invalidated	All invalidated
Deque end erasure	Erased elements only	Erased elements only

For map/set and unordered containers, references and pointers to erased elements are invalidated as well. For deque, these rules describe single-element operations; range operations can have additional position-dependent rules.

11. Interview Practice: Identify Iterator Invalidation
Try answering these questions before checking the answers.
Iterator invalidation quiz
0/6 answered

1. You have a vector iterator pointing to the first element. You insert an element at the end without reallocation. Is the iterator valid?

Yes

No

Only if vector size is 1



2. You insert an element into a std::list. What happens to existing iterators?

All are invalidated

Only the first iterator is invalidated

All existing iterators remain valid



3. What happens to iterators when an unordered_map rehashes?

Only the first iterator is invalidated

All iterators are invalidated

No iterators are invalidated



4. You erase an element from a std::map. What happens?

All iterators are invalidated

Only iterators to erased elements are invalidated

The next iterator is invalidated



5. You insert an element at the front of a deque. What happens to existing references?

All references are invalidated

References remain valid

Only the first reference is valid



6. You erase an element from the middle of a deque. What happens?

Only the erased iterator is invalidated

Only iterators after the erased position are invalidated

All iterators and references are invalidated


Check answers
Final interview takeaway: Always understand three things when modifying a container:
1. Does the operation cause reallocation or restructuring?
2. Which iterators become invalid?
3. Do references and pointers also become invalid?
These three questions will help you correctly explain iterator invalidation for almost every standard C++ container.
*/