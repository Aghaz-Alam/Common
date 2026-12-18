/*
Problem 40: Real-Time Sensor Frequency Monitoring
File: 40_Sensor_Frequency_Monitoring.cpp

Concepts: std::map, std::unordered_map, std::multiset, Frequency Counting.

Problem Statement
Create a sensor monitoring system that tracks the frequency of sensor readings.

Requirements
1. Accept a sequence of sensor readings.
2. Use unordered_map to count the frequency of each reading.
3. Use multiset to maintain readings in sorted order.
4. Display the frequency of each reading.
5. Find the most frequently occurring reading.
6. Display the median sensor reading.
7. Handle multiple readings having the same frequency.
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <map>
#include <set>
#include <iterator>

using namespace std;

int main()
{
    int n;

    cout << "Enter number of sensor readings: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of readings.\n";
        return 0;
    }

    vector<int> readings;

    unordered_map<int, int> frequency;

    multiset<int> sortedReadings;

    // Accept sensor readings
    cout << "Enter sensor readings:\n";

    for (int i = 0; i < n; i++)
    {
        int value;
        cin >> value;

        readings.push_back(value);

        // Count frequency
        frequency[value]++;

        // Maintain sorted readings
        sortedReadings.insert(value);
    }

    // Copy frequencies into map for sorted display
    map<int, int> sortedFrequency;

    for (const auto& entry : frequency)
    {
        sortedFrequency.insert({
            entry.first, entry.second
        });
    }

    // Display frequency of each reading
    cout << "\nSENSOR READING FREQUENCY\n";
    cout << "------------------------\n";

    for (const auto& entry : sortedFrequency)
    {
        cout << "Reading: " << entry.first
             << " | Frequency: " << entry.second << endl;
    }

    // Find maximum frequency
    int maxFrequency = 0;

    for (const auto& entry : frequency)
    {
        if (entry.second > maxFrequency)
        {
            maxFrequency = entry.second;
        }
    }

    // Display all readings having maximum frequency
    cout << "\nMOST FREQUENTLY OCCURRING READING(S)\n";
    cout << "------------------------------------\n";

    for (const auto& entry : sortedFrequency)
    {
        if (entry.second == maxFrequency)
        {
            cout << "Reading: " << entry.first
                 << " | Frequency: " << entry.second << endl;
        }
    }

    // Display readings in sorted order
    cout << "\nSORTED SENSOR READINGS\n";
    cout << "----------------------\n";

    for (const auto& value : sortedReadings)
    {
        cout << value << " ";
    }

    cout << endl;

    // Calculate median
    double median;

    auto it = sortedReadings.begin();

    if (n % 2 != 0)
    {
        // Odd number of readings
        advance(it, n / 2);

        median = *it;
    }
    else
    {
        // Even number of readings
        advance(it, n / 2 - 1);

        int firstMiddle = *it;

        ++it;

        int secondMiddle = *it;

        median = (firstMiddle + secondMiddle) / 2.0;
    }

    cout << "\nMEDIAN SENSOR READING\n";
    cout << "---------------------\n";

    cout << "Median: " << median << endl;

    cout << "\nTotal readings: " << n << endl;
    cout << "Unique readings: " << frequency.size() << endl;

    return 0;
}
/*
Sample Input
10
10 20 30 20 40 30 20 50 30 60

-----------------------
Expected Output
Enter number of sensor readings: 10
Enter sensor readings:

SENSOR READING FREQUENCY
------------------------
Reading: 10 | Frequency: 1
Reading: 20 | Frequency: 3
Reading: 30 | Frequency: 3
Reading: 40 | Frequency: 1
Reading: 50 | Frequency: 1
Reading: 60 | Frequency: 1

MOST FREQUENTLY OCCURRING READING(S)
------------------------------------
Reading: 20 | Frequency: 3
Reading: 30 | Frequency: 3

SORTED SENSOR READINGS
----------------------
10 20 20 20 30 30 30 40 50 60

MEDIAN SENSOR READING
---------------------
Median: 30

Total readings: 10
Unique readings: 6


----------------------------------
Understand the Concepts
A. Why are we using three different containers?
This problem demonstrates how different STL containers can work together.
Container	    Purpose	                                                Example
vector	        Store original input	                                10, 20, 30, 20
unordered_map	Count frequency	                                        20 -> 2
multiset	    Store readings in sorted order, including duplicates	10, 20, 20, 30
map	            Display frequency records in ascending reading order	10 -> 1, 20 -> 2

Notice that unordered_map and map both store key-value pairs, 
but their ordering behavior is different.
- unordered_map uses hashing and does not guarantee sorted iteration.
- map maintains keys in sorted order.


----------------------------------
B. Understanding frequency counting using unordered_map
Declaration:
unordered_map<int, int> frequency;

Here:
- Key (int): Sensor reading.
- Value (int): Number of occurrences.

For example, suppose the input is:
10 20 30 20 40 30 20

We want to calculate:
Reading	    Frequency
10	        1
20	        3
30	        2
40	        1

The important statement is:
frequency[value]++;

Let's understand how it works.
First occurrence of 20:
frequency[20]++;

If key 20 does not exist, operator[] creates it with the default integer value 0.

Then it increments:
20 -> 1

Second occurrence of 20:
20 -> 2

Third occurrence of 20:
20 -> 3

Therefore, one statement counts all occurrences.

----------------------------------
C. Understanding multiset for sorted readings
Declaration:
multiset<int> sortedReadings;

Why multiset instead of set?
Because sensor readings can repeat.

For example:
10 20 20 30 30 30 40

A set would remove duplicates:
10 20 30 40

But a multiset preserves them:
10 20 20 30 30 30 40

Insertion:
sortedReadings.insert(value);

The multiset automatically maintains ascending order.
You don't need to write a sorting algorithm.

----------------------------------
D. Why are we using map?
map<int, int> sortedFrequency;

We already counted frequencies using unordered_map.
However, the iteration order of unordered_map is unspecified.
To display frequency records in ascending order of sensor reading, we copy them into a map.
for (const auto& entry : frequency)
{
    sortedFrequency.insert({ entry.first, entry.second });
}

Here:
- entry.first = sensor reading.
- entry.second = frequency.
The map automatically sorts the readings.

For example:
unordered_map:
30 -> 2
10 -> 1
40 -> 1
20 -> 3

map:
10 -> 1
20 -> 3
30 -> 2
40 -> 1

The exact iteration order of the unordered map is not guaranteed.

----------------------------------
E. Finding the most frequently occurring reading
First, declare:
int maxFrequency = 0;

Now traverse the frequency map:
for (const auto& entry : frequency)
{
    if (entry.second > maxFrequency)
    {
        maxFrequency = entry.second;
    }
}

Remember:
entry.first

Represents the sensor reading.
entry.second

Represents its frequency.

Suppose the frequency data is:
Reading	Frequency
10	    1
20	    3
30	    3
40	    1

The maximum frequency is 3.
But there are two readings with frequency 3.
Therefore, we must not stop after finding the first maximum.

We use another loop:
for (const auto& entry : sortedFrequency)
{
    if (entry.second == maxFrequency)
    {
        cout << "Reading: " << entry.first << " | Frequency: " << entry.second << endl;
    }
}

This displays every reading having the maximum frequency.

----------------------------------
F. Understanding the median
The median is the middle value after arranging all readings in ascending order.

Our sorted readings are:
10 20 20 20 30 30 30 40 50 60

There are 10 readings.
Because 10 is even, we have two middle values:
- First middle value: 30
- Second middle value: 30
Median formula:
                Median = (First middle + Second middle)/2
                       = (30+30)/2 = 30

-----------------------------
Case 1: Odd number of readings
Suppose:
10 20 30 40 50

There are 5 readings.
The middle value is 30.

Code:
advance(it, n / 2);
median = *it;

Here:
n / 2 = 5 / 2 = 2

Integer division gives 2, so the iterator moves two positions from begin().

-----------------------------
Case 2: Even number of readings

Suppose:
10 20 30 40 50 60

There are 6 readings.
The middle values are 30 and 40.

Code:
advance(it, n / 2 - 1);
int firstMiddle = *it;
++it;
int secondMiddle = *it;
median = (firstMiddle + secondMiddle) / 2.0;

Let's understand:
advance(it, n / 2 - 1);

For 6 readings:
6 / 2 - 1 = 2

The iterator moves two positions:
10 20 30 40 50 60
      ^
Then:
int firstMiddle = *it;

Stores 30.
Next:
++it;

Moves to the next element, 40.

Finally:
median = (30 + 40) / 2.0;

Result:
35

Important: 
We use 2.0 instead of 2 to ensure floating-point division. 
Otherwise, integer division could discard a fractional result.



----------------------------------
G. Why use std::advance()?
advance(it, n / 2);

std::advance() moves an iterator forward or backward by a specified number of positions.

It is declared in:
#include <iterator>

For multiset, iterators are bidirectional iterators.

Therefore, moving an iterator by k positions takes O(k) time, not O(1).

-----------------------------
5. Important Test Cases
Input readings	        Most frequent	        Median
10 20 30 20 40	        20 (2 times)	        20
10 20 30 40	            All (1 time)	        25
10 10 20 20	            10 and 20 (2 times)	    15
5 5 5 5 5	            5 (5 times)	            5
10 20 30 40 50	        All (1 time)	        30
-10 -20 -10 0 20	    -10 (2 times)	        -10

Notice that when all readings have the same frequency, 
the program displays all of them as most frequent.

-----------------------------
6. Time Complexity
Let:
- n = total sensor readings.
- u = number of unique readings.
Operation	                                Average time complexity
Insert readings into vector	                O(n)
Frequency counting using unordered_map	    O(n)
Insert readings into multiset	            O(n log n)
Copy frequencies into map	                O(u log u)
Find maximum frequency	                    O(u)
Display tied maximum frequencies	        O(u)
Calculate median using advance	            O(n)
Display sorted readings	                    O(n)

Overall time complexity:O(nlog n)
Space complexity:O(n+u)
The vector and multiset store all readings, while the frequency containers store unique readings.

----------------------------------
Q1. Why use unordered_map for frequency counting?
Because it provides average O(1) insertion and lookup, making it suitable for counting repeated 
readings.


----------------------------------
Q2. Why use multiset instead of set?
Because sensor readings may contain duplicates, and we need to preserve every occurrence to 
calculate the correct median.


----------------------------------
Q3. Why do we need map when we already have unordered_map?
To display frequency records in ascending order of sensor reading. 
The unordered map does not guarantee sorted order.


----------------------------------
Q4. What happens if two readings have the same maximum frequency?
The program displays both because it uses a second loop to check every reading against maxFrequency.

----------------------------------
Q5. Why can not we calculate the median directly from unordered_map?
Because an unordered map stores unique readings and their counts, not the complete ordered sequence. 
The multiset preserves all occurrences in sorted order.

----------------------------------
Q6. What is the difference between map and unordered_map?
map	unordered_map
Ordered by key	No guaranteed iteration order
Typically implemented using a balanced tree	Uses hashing
O(log n) search	Average O(1) search
Unique keys	Unique keys

----------------------------------
Q7. What is the difference between set and multiset?
- set: Stores unique elements.
- multiset: Allows duplicate elements.

----------------------------------
Q8. Why use advance() for median calculation?

Because multiset iterators do not support direct random access like vector iterators. 
advance() moves the iterator to the required middle position.

Key takeaway: This problem combines frequency counting, duplicate preservation, sorting and 
statistical calculation. unordered_map is used for efficient frequency counting, 
multiset maintains the complete sorted sequence, and map provides sorted frequency output.
*/