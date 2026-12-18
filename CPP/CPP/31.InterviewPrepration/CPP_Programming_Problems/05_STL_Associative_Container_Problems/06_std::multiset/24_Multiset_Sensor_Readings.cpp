/*
Problem 24: Sensor Reading Frequency
File: 24_Multiset_Sensor_Readings.cpp

Concepts: std::multiset, Duplicate Elements, Sorted Storage, count().

Problem Statement
Create a sensor reading management system using std::multiset.

Requirements
1. Store sensor readings in a multiset.
2. Allow duplicate readings.
3. Display all readings in ascending order.
4. Count how many times a particular reading occurs.
5. Search for a specific reading.
6. Remove only one occurrence of a reading.
7. Remove all occurrences of a particular reading.
*/

#include <iostream>
#include <set>

int main()
{
    // Step 1: Create a multiset
    std::multiset<int> sensorReadings;

    // Step 2: Insert sensor readings
    sensorReadings.insert(25);
    sensorReadings.insert(30);
    sensorReadings.insert(20);
    sensorReadings.insert(25);
    sensorReadings.insert(35);
    sensorReadings.insert(30);
    sensorReadings.insert(25);
    sensorReadings.insert(40);
    sensorReadings.insert(30);

    // Step 3: Display readings in ascending order
    std::cout << "All Sensor Readings:\n";
    for (auto it = sensorReadings.begin(); it != sensorReadings.end(); ++it)
    {
        std::cout << *it << " ";
    }
    std::cout << '\n';

    // Step 4: Count occurrences of a particular reading
    int countReading = 25;

    std::size_t totalOccurrences = sensorReadings.count(countReading);
    std::cout << "\nReading " << countReading << " occurs " << totalOccurrences << " times.\n";

    // Step 5: Search for a specific reading
    int searchReading = 35;
    auto searchIt = sensorReadings.find(searchReading);
    if (searchIt != sensorReadings.end())
    {
        std::cout << "\nReading " << searchReading << " exists in the multiset.\n";
    }
    else
    {
        std::cout << "\nReading " << searchReading << " does not exist in the multiset.\n";
    }

    // Step 6: Remove only one occurrence of a reading
    int singleRemoveReading = 25;
    auto removeIt = sensorReadings.find(singleRemoveReading);
    if (removeIt != sensorReadings.end())
    {
        sensorReadings.erase(removeIt);

        std::cout << "\nOne occurrence of " << singleRemoveReading << " removed successfully.\n";
    }
    else
    {
        std::cout << "\nReading " << singleRemoveReading << " not found.\n";
    }

    // Display readings after removing one occurrence
    std::cout << "\nReadings after removing one occurrence:\n";
    for (auto it = sensorReadings.begin(); it != sensorReadings.end(); ++it)
    {
        std::cout << *it << " ";
    }
    std::cout << '\n';

    // Step 7: Remove all occurrences of a reading
    int allRemoveReading = 30;
    std::size_t removedCount = sensorReadings.erase(allRemoveReading);
    std::cout << "\nRemoved " << removedCount<< " occurrences of "<< allRemoveReading << ".\n";

    // Display final sensor readings
    std::cout << "\nFinal Sensor Readings:\n";
    for (auto it = sensorReadings.begin(); it != sensorReadings.end(); ++it)
    {
        std::cout << *it << " ";
    }
    std::cout << '\n';

    return 0;
}
/*
Expected Output
All Sensor Readings:
20 25 25 25 30 30 30 35 40

Reading 25 occurs 3 times.

Reading 35 exists in the multiset.

One occurrence of 25 removed successfully.

Readings after removing one occurrence:
20 25 25 30 30 30 35 40

Removed 3 occurrences of 30.

Final Sensor Readings:
20 25 25 35 40


------------------------------------------

A. Declaring a multiset
std::multiset<int> sensorReadings;

A multiset is an associative container that:
1. Stores elements in sorted order.
2. Allows duplicate elements.
3. Does not use separate keys and values.
4. Automatically maintains ascending order by default.

For example:
sensorReadings.insert(25);
sensorReadings.insert(30);
sensorReadings.insert(25);
sensorReadings.insert(20);

The elements are stored in sorted order:
20 25 25 30

Unlike multimap, multiset stores only elements, not key-value pairs.

---------------------------------
B. insert() — Add sensor readings
sensorReadings.insert(25);
sensorReadings.insert(25);
sensorReadings.insert(25);

All three insertions are accepted.
The resulting multiset contains three occurrences of 25.

--------------------------------
C. count() — Count duplicate readings
std::size_t total = sensorReadings.count(25);

This returns the total number of occurrences of 25.

For example:
20 25 25 25 30 30 35

Here:
sensorReadings.count(25);
Returns 3.

----------------------------
D. find() — Search for a reading
auto it = sensorReadings.find(35);

if (it != sensorReadings.end())
{
    std::cout << "Reading found";
}

- If the reading exists, find() returns an iterator to one matching occurrence.
- If it does not exist, find() returns end().
Important: When duplicate values exist, find() returns an iterator to one of those occurrences, 
not all of them.

-----------------------------
E. Remove only one occurrence
This is one of the most important concepts in this problem.
auto it = sensorReadings.find(25);

if (it != sensorReadings.end())
{
    sensorReadings.erase(it);
}

Here, find(25) returns an iterator to one occurrence of 25.
When we pass that iterator to erase(), only that particular element is removed.

Example:
BEFORE REMOVAL
20 25 25 25 30 30 35

AFTER erase(iterator)
20 25 25 30 30 35

Only one occurrence of 25 is removed.

---------------------------
F. Remove all occurrences
sensorReadings.erase(30);

This removes every occurrence of 30.

Example:
BEFORE REMOVAL
20 25 25 30 30 30 35

AFTER erase(key)
20 25 25 35

The return value tells us how many elements were removed:
std::size_t removedCount = sensorReadings.erase(30);

In this example, removedCount is 3.

-----------------------------
4. Very Important: Difference Between erase() Overloads
This is a common C++ interview question.
Statement	What happens?
sensorReadings.erase(25);	Removes all occurrences of 25
sensorReadings.erase(it);	Removes only the element pointed to by it
sensorReadings.erase(first, last);	Removes all elements in the iterator range [first, last)

Remember this distinction:
- erase(value) removes all matching values.
- erase(iterator) removes one specific element.

---------------------------
5. Requirement Verification
Requirement	Implementation
1. Store sensor readings in a multiset	std::multiset<int>
2. Allow duplicate readings	Multiple insert() calls with identical values
3. Display ascending order	Iterate using begin() and end()
4. Count occurrences	count()
5. Search for a reading	find()
6. Remove one occurrence	erase(iterator)
7. Remove all occurrences	erase(value)

All 7 requirements satisfied

-------------------------------
6. Time Complexity
Let n be the total number of sensor readings and k be the number of occurrences of a particular reading.
Operation	Time complexity
Insert	O(log n)
Search using find()	O(log n)
Count occurrences	O(log n + k)
Remove one occurrence using iterator	Amortized O(1)
Remove all occurrences using key	O(log n + k)
Display all readings	O(n)


--------------------------------
7. Interview Questions and Answers
1. What is the difference between set and multiset?
- set stores unique elements.
- multiset allows duplicate elements.
- Both store elements in sorted order by default.

--------------------------------
2. Can a multiset store duplicate values?
Yes. Unlike set, multiset accepts multiple occurrences of the same value.

--------------------------------
3. How do you remove only one occurrence from a multiset?
Use find() to obtain an iterator and pass that iterator to erase().
auto it = sensorReadings.find(25);
if (it != sensorReadings.end())
{
    sensorReadings.erase(it);
}

------------------------
4. How do you remove all occurrences of a particular value?
Pass the value directly to erase().
sensorReadings.erase(25);

----------------------------
5. What does count() return in a multiset?
It returns the total number of occurrences of the specified element.

----------------------------
6. Does a multiset maintain insertion order?
No. It maintains sorted order according to its comparison rule, not insertion order.

Important learning point: Problem 24 introduces std::multiset, which stores duplicate values directly. 
Pay special attention to the difference between erase(iterator) and erase(value) because 
it is one of the most important distinctions when working with duplicate elements in STL containers.
*/