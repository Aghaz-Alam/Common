/*
Problem 43: Top K Frequent Elements
File: 43_Top_K_Frequent_Elements.cpp

Concepts: unordered_map, priority_queue, Custom Comparator, Frequency Counting.

Problem Statement

Find the K most frequently occurring elements in an integer array.

Requirements
1. Create an integer vector containing repeated values.
2. Use unordered_map to count element frequencies.
3. Store frequency and element information.
4. Use a priority queue with a custom comparator.
5. Find the K most frequent elements.
6. If frequencies are equal, use ascending element order as the tie-breaker.
7. Display the top K elements.
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>

using namespace std;

// Custom comparator for priority_queue
struct FrequencyComparator
{
    bool operator()(const pair<int, int>& a,
                    const pair<int, int>& b) const
    {
        // Higher frequency gets higher priority
        if (a.first != b.first)
        {
            return a.first < b.first;
        }

        // If frequencies are equal,
        // smaller element gets higher priority
        return a.second > b.second;
    }
};

int main()
{
    // Requirement 1: Create vector with repeated values
    vector<int> numbers =
    {
        4, 4, 4, 2, 2, 2, 2, 1, 1, 3, 3, 5
    };

    int k = 3;

    // Requirement 2: Count element frequencies
    unordered_map<int, int> frequency;

    for (int i = 0; i < numbers.size(); i++)
    {
        frequency[numbers[i]]++;
    }

    // Display frequency of each element
    cout << "========== ELEMENT FREQUENCY ==========\n";

    for (const auto& entry : frequency)
    {
        cout << "Element: " << entry.first
             << " | Frequency: " << entry.second << '\n';
    }

    // Requirement 3 and 4:
    // Store frequency and element information in priority_queue
    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        FrequencyComparator
    > maxHeap;

    for (const auto& entry : frequency)
    {
        // first  = frequency
        // second = element
        maxHeap.push({entry.second, entry.first});
    }

    // Validate K
    if (k <= 0 || k > frequency.size())
    {
        cout << "\nInvalid K value.\n";
        return 0;
    }

    // Requirement 5, 6 and 7:
    // Extract K most frequent elements
    cout << "\n========== TOP " << k
         << " FREQUENT ELEMENTS ==========\n";

    for (int i = 0; i < k; i++)
    {
        pair<int, int> topElement = maxHeap.top();

        cout << "Element: " << topElement.second
             << " | Frequency: " << topElement.first << '\n';

        maxHeap.pop();
    }

    return 0;
}
/*
Expected output

========== ELEMENT FREQUENCY ==========
Element: 5 | Frequency: 1
Element: 3 | Frequency: 2
Element: 1 | Frequency: 2
Element: 2 | Frequency: 4
Element: 4 | Frequency: 3

========== TOP 3 FREQUENT ELEMENTS ==========
Element: 2 | Frequency: 4
Element: 4 | Frequency: 3
Element: 1 | Frequency: 2

Note: 
The frequency display order can vary because unordered_map does not maintain 
sorted order. 
The top-K output follows the custom priority rules and is deterministic for this input.

--------------------------------
Detailed explanation
A. unordered_map — Frequency counting
unordered_map<int, int> frequency;

We use this container to store:
- Key (first): Integer element.
- Value (second): Number of occurrences.
The frequency-counting statement is:
frequency[numbers[i]]++;

Suppose the current element is 4.
Occurrence	        Operation	    Stored frequency
First 4	            frequency[4]++	1
Second 4	        frequency[4]++	2
Third 4	            frequency[4]++	3

The same process happens for every element.

After processing the complete vector:
Frequency table
Element	    Frequency
1	        2
2	        4
3	        2
4	        3
5	        1

-------------------------------
B. priority_queue — Understanding the container
A priority_queue is a container adapter that always provides access to the 
element with the highest priority.

Unlike a normal queue, it does not follow FIFO (First In, First Out).

For a normal queue:
- First inserted element is removed first.

For a priority queue:
- Highest-priority element is accessed first.

Declaration:
priority_queue<int> pq;

By default, this creates a max-heap.
Example:
priority_queue<int> pq;

pq.push(10);
pq.push(50);
pq.push(20);

cout << pq.top();

Output:
50

Even though 10 was inserted first, 
50 is at the top because it has the highest priority under the default ordering.

-------------------------------
C. Why do we need a custom comparator?
Our problem has two conditions:
1. Higher frequency must come first.
2. If frequencies are equal, smaller element must come first.
The default priority queue cannot directly implement both of these rules 
for our frequency-element records.

Therefore, we create a custom comparator.

First, understand the data we store:
pair<int, int>

We use this pair as follows:
first  = frequency
second = element

For example:
{4, 2}

Means element 2 has frequency 4.

Our priority queue declaration is:
priority_queue<
    pair<int, int>,
    vector<pair<int, int>>,
    FrequencyComparator
> maxHeap;


Let's understand its three template arguments:
Argument	            Meaning
pair<int,int>	        Type of each element stored in the heap
vector<pair<int,int>>	Underlying container used to store heap elements
FrequencyComparator	    Custom rule used to determine priority

-----------------------------

Q1. Why do we use unordered_map in this problem?
To count the frequency of each unique element efficiently. 
Its average insertion and lookup complexity is O(1).


Q2. Why do we use a priority queue?
To retrieve elements in priority order without sorting the complete frequency 
collection.


Q3. What is the difference between priority_queue and queue?
A normal queue follows FIFO order. 
A priority queue retrieves elements based on priority.


Q4. What is a custom comparator?
A custom comparator defines how elements should be prioritized or ordered. 
Here, it prioritizes higher frequencies and then smaller element values.


Q5. Why does the comparator return a.first < b.first?
Because the element with a smaller frequency must have lower priority. 
Therefore, a larger frequency appears at the top.


Q6. Why do we return a.second > b.second for equal frequencies?
Because the larger element must have lower priority, 
ensuring that the smaller element appears first.


Q7. What is the difference between top() and pop()?
- top() accesses the highest-priority element.
- pop() removes that element.


Q8. Does priority_queue automatically sort all elements?
No. It maintains a heap structure that allows access to the highest-priority element. 
It does not maintain a fully sorted sequence.


Q9. What happens if K is greater than the number of unique elements?
The requested number of results is unavailable. 
We validate K against the frequency map's size before extracting elements.


Q10. Can two elements have the same frequency?
Yes. Our custom comparator handles this by prioritizing the smaller element.

*/