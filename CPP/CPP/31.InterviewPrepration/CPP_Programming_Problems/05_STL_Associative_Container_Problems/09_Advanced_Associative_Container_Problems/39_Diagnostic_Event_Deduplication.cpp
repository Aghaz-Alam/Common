/*
Problem 39: Diagnostic Event Deduplication and Sorting
File: 39_Diagnostic_Event_Deduplication.cpp

Concepts: std::map, std::set, Custom Comparators, Duplicate Handling, Sorting.

Problem Statement
Create a diagnostic event processing system that removes duplicate event IDs and sorts the remaining records.

Requirements
1. Create a DiagnosticEvent structure containing event ID and severity.
2. Store multiple diagnostic events in a vector.
3. Remove duplicate events based on event ID.
4. Retain the event with the highest severity if duplicate IDs have different severities.
5. Sort the remaining events by severity in descending order.
6. If severity is equal, sort by event ID in ascending order.
7. Display the final diagnostic event records.
*/


#include <iostream>
#include <vector>
#include <map>
#include <set>

using namespace std;
// Structure representing a diagnostic event
struct DiagnosticEvent
{
    int eventId;
    int severity;

    DiagnosticEvent(int id, int sev)
        : eventId(id), severity(sev)
    {
    }
};

// Custom comparator for sorting diagnostic events
struct DiagnosticEventComparator
{
    bool operator()(const DiagnosticEvent& e1,
                    const DiagnosticEvent& e2) const
    {
        // Higher severity comes first
        if (e1.severity != e2.severity)
        {
            return e1.severity > e2.severity;
        }

        // If severity is equal, smaller event ID comes first
        return e1.eventId < e2.eventId;
    }
};

int main()
{
    // Store multiple diagnostic events
    vector<DiagnosticEvent> events =
    {
        DiagnosticEvent(1001, 3),
        DiagnosticEvent(1002, 5),
        DiagnosticEvent(1003, 2),
        DiagnosticEvent(1001, 5),
        DiagnosticEvent(1004, 4),
        DiagnosticEvent(1002, 3),
        DiagnosticEvent(1003, 4),
        DiagnosticEvent(1005, 5),
        DiagnosticEvent(1004, 2),
        DiagnosticEvent(1006, 3)
    };

    cout << "ORIGINAL DIAGNOSTIC EVENTS\n";
    cout << "--------------------------\n";

    for (const auto& event : events)
    {
        cout << "Event ID: " << event.eventId
             << " | Severity: " << event.severity << endl;
    }

    // Stage 1: Remove duplicates and retain highest severity
    map<int, int> highestSeverity;

    for (const auto& event : events)
    {
        auto it = highestSeverity.find(event.eventId);

        if (it == highestSeverity.end())
        {
            // First occurrence of this event ID
            highestSeverity.insert({
                event.eventId, event.severity
            });
        }
        else if (event.severity > it->second)
        {
            // Update only when a higher severity is found
            it->second = event.severity;
        }
    }

    // Stage 2: Sort unique events using a custom comparator
    set<DiagnosticEvent, DiagnosticEventComparator> sortedEvents;

    for (const auto& entry : highestSeverity)
    {
        sortedEvents.insert(
            DiagnosticEvent(entry.first, entry.second)
        );
    }

    // Display final diagnostic events
    cout << "\nFINAL DIAGNOSTIC EVENTS\n";
    cout << "----------------------\n";

    for (const auto& event : sortedEvents)
    {
        cout << "Event ID: " << event.eventId
             << " | Severity: " << event.severity << endl;
    }

    cout << "\nOriginal event count: " << events.size() << endl;
    cout << "Unique event count: " << sortedEvents.size() << endl;
    cout << "Duplicate events removed: "
         << events.size() - sortedEvents.size() << endl;

    return 0;
}
/*
Expected Output
ORIGINAL DIAGNOSTIC EVENTS
--------------------------
Event ID: 1001 | Severity: 3
Event ID: 1002 | Severity: 5
Event ID: 1003 | Severity: 2
Event ID: 1001 | Severity: 5
Event ID: 1004 | Severity: 4
Event ID: 1002 | Severity: 3
Event ID: 1003 | Severity: 4
Event ID: 1005 | Severity: 5
Event ID: 1004 | Severity: 2
Event ID: 1006 | Severity: 3

FINAL DIAGNOSTIC EVENTS
----------------------
Event ID: 1001 | Severity: 5
Event ID: 1002 | Severity: 5
Event ID: 1005 | Severity: 5
Event ID: 1004 | Severity: 4
Event ID: 1003 | Severity: 4
Event ID: 1006 | Severity: 3

Original event count: 10
Unique event count: 6
Duplicate events removed: 4


------------------------------
Understand the Concepts
A. Understanding the DiagnosticEvent structure
struct DiagnosticEvent
{
    int eventId;
    int severity;
    DiagnosticEvent(int id, int sev) : eventId(id), severity(sev)
    {
    }
};

Each diagnostic event contains two values:
Member	            Meaning	                                Example
eventId	            Unique diagnostic event identifier	    1001
severity	        Importance or seriousness of the event	5

For this example, assume severity levels range from 1 to 5, with 5 representing the highest severity.

Creating an object:
DiagnosticEvent e1(1001, 3);
This creates an event with ID 1001 and severity 3.

------------------------------
B. Why do we use a vector?
vector<DiagnosticEvent> events = {
    DiagnosticEvent(1001, 3),
    DiagnosticEvent(1002, 5),
    DiagnosticEvent(1003, 2),
    DiagnosticEvent(1001, 5)
};
The vector stores all incoming diagnostic events, including duplicates.

For example:
1001 -> Severity 3
1002 -> Severity 5
1003 -> Severity 2
1001 -> Severity 5

Here, event ID 1001 appears twice.
We cannot simply discard the second occurrence because its severity is higher.
We must compare both records and retain severity 5.

------------------------------
C. Stage 1 — Remove duplicates using std::map
We declare:
map<int, int> highestSeverity;

Here:
- Key: Event ID.
- Value: Highest severity found for that event ID.

Example:
Map key (event ID)	Map value (severity)
1001	5
1002	5
1003	4
1004	4
1005	5
1006	3

The map automatically maintains unique event IDs.

Step 1: Search for the event ID
auto it = highestSeverity.find(event.eventId);

The find() function searches for the event ID.

It returns:
- An iterator pointing to the matching element if found.
- highestSeverity.end() if not found.

Step 2: Handle the first occurrence
if (it == highestSeverity.end())
{
    highestSeverity.insert({ event.eventId, event.severity});
}
If the event ID does not exist, insert it with its current severity.

For example:
Event ID: 1001
Severity: 3

The map becomes:
1001 -> 3

Step 3: Handle duplicate event IDs
else if (event.severity > it->second)
{
    it->second = event.severity;
}
This is the most important condition.

Suppose the next event is:
Event ID: 1001
Severity: 5

The map already contains:
1001 -> 3


The condition becomes:
5 > 3


Result: true.

Therefore:
it->second = event.severity;


Updates the existing severity from 3 to 5.

The map now contains:
1001 -> 5


If a later duplicate has severity 2, the condition becomes:
2 > 5


Result: false.

The existing severity remains 5.

Important: We update only when the new severity is greater. This guarantees that the highest severity is retained.
D. Visualize Stage 1 — Deduplication
Consider these input records:
Original records
1001	3
1002	5
1001	5
1002	3
1001	4


After deduplication
Event ID	Highest severity
1001	5
1002	5

Event 1001 appeared three times, but only its highest severity was retained. Event 1002 appeared twice, and its highest severity was retained.

E. Stage 2 — Sort using std::set
After deduplication, we still need to sort events according to two conditions:
1. Severity descending.
2. Event ID ascending when severity is equal.
We declare:
set<DiagnosticEvent, DiagnosticEventComparator> sortedEvents;


Here:
Parameter	Meaning
DiagnosticEvent	Element type
DiagnosticEventComparator	Custom sorting rule

A std::set automatically maintains sorted, unique elements according to its comparator.
F. Understanding the custom comparator
struct DiagnosticEventComparator
{
    bool operator()(const DiagnosticEvent& e1,
                    const DiagnosticEvent& e2) const
    {
        if (e1.severity != e2.severity)
        {
            return e1.severity > e2.severity;
        }

        return e1.eventId < e2.eventId;
    }
};


Let's understand both conditions.

Condition 1: Severity descending
if (e1.severity != e2.severity)
{
    return e1.severity > e2.severity;
}


Suppose:
Event A: Severity 5
Event B: Severity 3


The comparison is:
5 > 3


Result: true.

Therefore, severity 5 appears before severity 3.

Condition 2: Event ID ascending
return e1.eventId < e2.eventId;


This executes when both events have the same severity.

For example:
Event A: ID 1001, Severity 5
Event B: ID 1002, Severity 5


The comparison is:
1001 < 1002


Result: true.

Therefore, event ID 1001 appears before event ID 1002.
G. How do we transfer map records into the set?
for (const auto& entry : highestSeverity)
{
    sortedEvents.insert(
        DiagnosticEvent(entry.first, entry.second)
    );
}


Remember the map structure:
map<int, int> highestSeverity;


Therefore:
Expression	Meaning
entry.first	Event ID
entry.second	Highest severity

We create a new DiagnosticEvent object using these two values and insert it into the set.

The set automatically applies the custom comparator.
H. Why do we need both map and set?
This is an important design question.
std::map	std::set
Removes duplicate event IDs	Maintains final event ordering
Key is event ID	Element is complete event object
Value is highest severity	Comparator checks severity and ID
Updates severity when a higher value appears	Automatically sorts events

Why not use only a set?

A set with the sorting comparator would not automatically retain the highest severity for a duplicate event ID.

For example:
(1001, 3)
(1001, 5)


The comparator considers these different elements because their severities differ. Both could be stored in the set.

That would violate the requirement to retain only the highest-severity record for each event ID.

Using the map first solves this problem.
4. Final Sorting Result
After deduplication, the records are:
Event ID	Highest severity
1001	5
1002	5
1003	4
1004	4
1005	5
1006	3

After sorting:
Execution order	Event ID	Severity
1	1001	5
2	1002	5
3	1005	5
4	1004	4
5	1003	4
6	1006	3

Notice that:
- Severity 5 appears first.
- Severity 4 appears next.
- Severity 3 appears last.
- Within severity 5, IDs are ascending.
- Within severity 4, IDs are ascending.
Correction to the ordering shown above: For equal severity 4, event ID 1003 must appear before 1004. The correct final output is:
FINAL DIAGNOSTIC EVENTS
----------------------
Event ID: 1001 | Severity: 5
Event ID: 1002 | Severity: 5
Event ID: 1005 | Severity: 5
Event ID: 1003 | Severity: 4
Event ID: 1004 | Severity: 4
Event ID: 1006 | Severity: 3

Original event count: 10
Unique event count: 6
Duplicate events removed: 4


5. Important C++ Concepts
A. Why use it->second?
it->second = event.severity;


The map is declared as:
map<int, int> highestSeverity;


Each map element is a key-value pair.
- it->first represents the event ID.
- it->second represents the severity.
Therefore, updating it->second changes the severity without changing the event ID.
B. Why use const auto& in loops?
for (const auto& event : events)


- auto automatically determines the element type.
- & avoids copying the complete object.
- const prevents accidental modification.
This is useful when iterating over containers containing user-defined objects.
C. How does std::set determine uniqueness?
The set does not use operator== to determine uniqueness.

It uses the comparator.

Two elements are considered equivalent when:
!compare(a, b) && !compare(b, a)


In our comparator, both severity and event ID determine the ordering.

Because the map has already removed duplicate event IDs, the final set receives only one record per ID.
6. Time Complexity
Let:
- n = number of original diagnostic events.
- u = number of unique event IDs.
Operation	Time complexity
Store original events in vector	O(n)
Deduplicate using map	O(n log u)
Insert unique records into set	O(u log u)
Display final records	O(u)

Overall time complexity:
\[
O(n\log u + u\log u)
\]

Since u cannot be greater than n, the overall complexity is:
\[
\boxed{O(n\log n)}
\]

Space complexity: O(n), considering the original vector, map and set.


-------------------------------
Q1. Why are we using std::map in this problem?
To maintain one record per event ID and retain the highest severity for that ID.


Q2. Why are we using std::set?
To automatically sort the remaining diagnostic events using our custom comparator.


Q3. Why can't we directly insert all events into the set?
Because two records with the same event ID but different severities would 
be considered different by our comparator. Both could be inserted.


Q4. What happens when a duplicate event has lower severity?
The condition event.severity > it->second becomes false, 
so the existing higher severity remains unchanged.


Q5. What happens when duplicate events have the same severity?
No update is required. The existing record already has the maximum severity.


Q6. Why use > for severity and < for event ID?
- > sorts severity in descending order.
- < sorts event ID in ascending order.


Q7. Can we use unordered_map instead of map?
Yes. It can perform deduplication using average O(1) lookup and insertion. 
The final set can still perform sorting. 
However, this solution uses map to demonstrate ordered associative containers.


Q8. What happens if two records have the same event ID and severity?
The map identifies them using the same key, and no additional record is created.

Key takeaway: 
This problem demonstrates how to combine multiple STL containers to solve a practical 
data-processing task: use vector for incoming records, map for deduplication and 
maximum-value retention, and set with a custom comparator for final sorting.
*/