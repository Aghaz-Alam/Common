/*
Problem 28: Descending Order Set
File: 28_Set_Custom_Descending_Comparator.cpp

Concepts: Custom Comparator, Function Object, std::set, std::greater.

Problem Statement
Create a set that stores unique integers in descending order.

Requirements
1. Create a set using a custom comparator.
2. Insert multiple integer values.
3. Insert duplicate values.
4. Display elements in descending order.
5. Implement the comparator using a function object.
6. Compare the output with a default ascending-order set.
*/

#include <iostream>
#include <set>
// Step 1: Create a custom comparator using a function object
class DescendingOrder
{
  public:
    bool operator()(int a, int b) const
    {
        return a > b;
    }
};

int main()
{
    // Step 2: Create sets
    std::set<int> ascendingSet;
    std::set<int, DescendingOrder> descendingSet;

    // Step 3: Insert values into both sets
    int numbers[] = {50, 20, 40, 10, 30, 20, 50, 60, 40};
    int size = sizeof(numbers) / sizeof(numbers[0]);
    for (int i = 0; i < size; ++i)
    {
        ascendingSet.insert(numbers[i]);
        descendingSet.insert(numbers[i]);
    }

    // Step 4: Display default ascending-order set
    std::cout << "Elements in Ascending Order:\n";
    for (auto it = ascendingSet.begin(); it != ascendingSet.end(); ++it)
    {
        std::cout << *it << " ";
    }
    std::cout << '\n';

    // Step 5: Display custom descending-order set
    std::cout << "\nElements in Descending Order:\n";
    for (auto it = descendingSet.begin(); it != descendingSet.end(); ++it)
    {
        std::cout << *it << " ";
    }
    std::cout << '\n';

    // Step 6: Display sizes to demonstrate duplicate removal
    std::cout << "\nAscending Set Size: " << ascendingSet.size() << '\n';
    std::cout << "Descending Set Size: " << descendingSet.size() << '\n';

    return 0;
}
/*
Expected Output
Elements in Ascending Order:
10 20 30 40 50 60

Elements in Descending Order:
60 50 40 30 20 10

Ascending Set Size: 6
Descending Set Size: 6

Notice that both sets contain the same six unique values, but their ordering is different.

---------------------------------------

A. What is a comparator?
A comparator is a function or callable object that tells an STL container 
how to compare two elements.

For example:
bool compare(int a, int b)
{
    return a < b;
}

This comparison places smaller values before larger values.

For descending order, we use:
bool compare(int a, int b)
{
    return a > b;
}

This places larger values before smaller values.


-------------------------
B. Implementing a comparator using a function object
class DescendingOrder
{
  public:
    bool operator()(int a, int b) const
    {
        return a > b;
    }
};

Let's understand each part.
1. class DescendingOrder
We create a class that represents our custom comparison rule.

-------------------------
2. operator()
bool operator()(int a, int b) const

This overloads the function call operator.
It allows an object of this class to be called like a function.

For example:
DescendingOrder compare;
std::cout << compare(50, 20);

Output:
1

Why?
Because:
50 > 20

is true.

-------------------------
3. Why return bool?
The comparator must return either:
- true: The first element should come before the second element.
- false: The first element should not come before the second element.

-------------------------
4. Why use const?
bool operator()(int a, int b) const

The const after the parameter list means the function does not modify the comparator object's state.
It allows the comparator to be called on a const comparator object.

-------------------------
4. How Does the Comparator Work Inside std::set?
Consider these values:
50 20 40 10 30 60

Our comparator is:
return a > b;

The set uses this comparison rule to arrange elements.

Default set
Uses std::less<int> by default
10 20 30 40 50 60

Custom descending set
Uses DescendingOrder
60 50 40 30 20 10

For descending order:
Comparison	Result	Meaning
50 > 20	    true	50 comes before 20
40 > 30	    true	40 comes before 30
10 > 60	    false	10 does not come before 60

The comparator determines the ordering of elements in the set.


-------------------------
5. How Does std::set Remove Duplicates?
Consider:
int numbers[] = {50, 20, 40, 10, 30, 20, 50, 60, 40};


There are nine input values.

But these values are repeated:
- 20 appears twice.
- 40 appears twice.
- 50 appears twice.
Both sets store only unique values.
Input:
50 20 40 10 30 20 50 60 40

Unique values:
10 20 30 40 50 60

Changing the comparator changes the order, not the uniqueness rule.

-------------------------
6. Alternative: Using std::greater<int>
C++ already provides a standard function object called std::greater.

Instead of creating our own comparator class, we can write:
std::set<int, std::greater<int>> descendingSet;

It also stores elements in descending order.

Example:
#include <iostream>
#include <set>
#include <functional>

int main(){
    std::set<int, std::greater<int>> numbers;

    numbers.insert(10);
    numbers.insert(50);
    numbers.insert(30);
    numbers.insert(20);

    for (auto it = numbers.begin();it != numbers.end(); ++it)
    {
        std::cout << *it << " ";
    }

    return 0;
}

Output:
50 30 20 10

Difference:
Custom function object	        Standard function object
DescendingOrder	                std::greater<int>
User defines comparison logic	STL provides comparison logic
Useful for custom rules	        Useful for standard descending order
Requires a class or struct	    Requires <functional>

-------------------------------------
7. Requirement Verification
Requirement	                                    Implementation
1. Create set using custom comparator	        std::set<int, DescendingOrder>
2. Insert multiple integer values	            insert()
3. Insert duplicate values	                    Repeated values in array
4. Display descending order	                    Iterate through descendingSet
5. Implement comparator using function object	DescendingOrder with operator()
6. Compare with default ascending set	        ascendingSet and descendingSet

All 6 requirements satisfied

-------------------------------------
8. Time Complexity
Let n be the number of input elements and u be the number of unique elements.
Operation	                        Time complexity
Insert one element	                O(log u)
Insert all n elements	            O(n log u)
Search an element	                O(log u)
Display all unique elements	        O(u)
Compare two integers in comparator	O(1)


-------------------------------------

1. What is a custom comparator?
A custom comparator defines how elements should be compared and ordered inside an STL container.

2. What is a function object (functor)?
A function object is an object of a class that overloads operator(), 
allowing the object to be called like a function.

3. Why do we use operator() in the comparator?
It allows the STL container to call the comparator object using function-call syntax.

4. What does return a > b mean?
It tells the container that a should come before b when a is greater than b.

5. Does a descending comparator allow duplicate elements?
No. The comparator controls ordering, not whether duplicates are allowed. 
std::set still stores only unique elements.

6. What is the difference between std::set<int> and std::set<int, std::greater<int>>?
- std::set<int> stores unique elements in ascending order.
- std::set<int, std::greater<int>> stores unique elements in descending order.

7. Can we use a lambda expression as a comparator?
Yes. A lambda can be used as a comparator, but this problem specifically requires 
implementing the comparator using a function object.

Important learning point: A comparator controls the ordering of elements in an STL 
associative container. 
A function object allows us to define custom comparison rules using operator(). 
Remember that std::set uses the comparator for both ordering and determining key equivalence; 
it does not simply check whether a == b.
*/