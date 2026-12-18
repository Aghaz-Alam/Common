/*
Problem 44: First Unique Element in a Data Stream
File: 44_First_Unique_Element_Stream.cpp

Concepts: unordered_map, queue, Frequency Counting, Stream Processing.

Problem Statement
Find the first non-repeating element while processing a continuous data stream.

Requirements
1. Process integer values one by one.
2. Use unordered_map to maintain element frequencies.
3. Use a queue to maintain arrival order.
4. After each insertion, identify the first non-repeating element.
5. Remove elements from the front when their frequency becomes greater than one.
6. Display the first unique element after each input.
7. Display an appropriate message when no unique element exists.
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>

using namespace std;

int main()
{
    // Requirement 1: Input data stream
    vector<int> stream = {10, 20, 10, 30, 20, 40, 30, 50};

    // Requirement 2: Maintain element frequencies
    unordered_map<int, int> frequency;

    // Requirement 3: Maintain arrival order
    queue<int> elementQueue;

    cout << "========== FIRST UNIQUE ELEMENT IN DATA STREAM ==========\n";

    // Process elements one by one
    for (int i = 0; i < stream.size(); i++)
    {
        int currentElement = stream[i];

        // Update frequency
        frequency[currentElement]++;

        // Insert the new element into the queue
        elementQueue.push(currentElement);

        // Remove elements whose frequency is greater than one
        while (!elementQueue.empty() &&
               frequency[elementQueue.front()] > 1)
        {
            elementQueue.pop();
        }

        // Display the first non-repeating element
        cout << "\nNew Element: " << currentElement << '\n';

        if (!elementQueue.empty())
        {
            cout << "First Unique Element: "
                 << elementQueue.front() << '\n';
        }
        else
        {
            cout << "No unique element exists.\n";
        }
    }

    return 0;
}
/*
Expected output

========== FIRST UNIQUE ELEMENT IN DATA STREAM ==========

New Element: 10
First Unique Element: 10

New Element: 20
First Unique Element: 10

New Element: 10
First Unique Element: 20

New Element: 30
First Unique Element: 20

New Element: 20
First Unique Element: 30

New Element: 40
First Unique Element: 30

New Element: 30
First Unique Element: 40

New Element: 50
First Unique Element: 40


--------------------------------------------
Detailed explanation
A. unordered_map<int, int> — Frequency counting
unordered_map<int, int> frequency;

This container stores the frequency of each integer.
- Key (first): Element.
- Value (second): Number of times the element has appeared.

For example, after processing:
10, 20, 10, 30

The frequency information is:
Element	Frequency
10	    2
20	    1
30	    1

The statement:
frequency[currentElement]++;

updates the frequency.

If the element does not exist, operator[] creates it with an initial value of zero, 
and then increments it.

----------------------------
B. queue<int> — Maintaining arrival order
queue<int> elementQueue;

A queue follows FIFO:
First In, First Out.

The element inserted first is the element removed first.

Important queue operations:
Function	        Purpose
push(value)	        Inserts an element at the back
front()	            Returns the front element
pop()	            Removes the front element
empty()	            Checks whether the queue is empty
size()	            Returns the number of elements

Example:
queue<int> q;
q.push(10);
q.push(20);
q.push(30);
cout << q.front();

Output:
10

Even though 20 and 30 were inserted later, 10 remains at the front.

------------------------------
C. Why do we need both unordered_map and queue?
This is the most important concept in Problem 44.
The unordered_map tells us whether an element is unique.
The queue tells us which element arrived first.

Consider this stream:
10, 20, 10, 30

After processing all four values:
Element	Frequency	Unique?
10	    2	        No
20	    1	        Yes
30	    1	        Yes

Both 20 and 30 are unique, but 20 arrived earlier.

Therefore, the answer is 20.
The map alone cannot provide arrival order because unordered_map does not maintain it.
The queue alone cannot determine whether an element is repeated.
Combining both containers solves the problem.


---------------------------------------
Q1. Why do we use both queue and unordered_map?
The queue maintains arrival order, while the unordered map maintains 
frequency information.


Q2. Why can't we use only an unordered map?
An unordered map does not preserve the insertion order required to identify the 
first unique element.


Q3. Why can't we use only a queue?
A queue maintains arrival order but cannot independently determine whether an 
element has appeared multiple times.


Q4. Why do we use while instead of if?
Because multiple consecutive elements at the front may have become repeated. 
We need to remove all of them.


Q5. Why do we check !elementQueue.empty() before calling front()?
Calling front() on an empty queue is invalid. The condition prevents that situation.


Q6. Does pop() return the removed element?
No. pop() only removes the front element. 
Use front() before pop() if you need to access its value.


Q7. What is the average time complexity of this solution?
O(n), because each input element is inserted once and removed at most once, 
with average O(1) frequency updates.


Q8. What happens when all elements become repeated?
The queue becomes empty, and the program displays No unique element exists.


Q9. Can the same element appear multiple times in the queue?
Yes. We insert every arriving element. Repeated occurrences are removed when 
they reach the front and their frequency is greater than one.



Q10. Is this suitable for a real-time data stream?
Yes. It processes each new element incrementally rather than needing to sort or 
reprocess the entire input. 
The queue and frequency map maintain the information needed for the next result.
*/