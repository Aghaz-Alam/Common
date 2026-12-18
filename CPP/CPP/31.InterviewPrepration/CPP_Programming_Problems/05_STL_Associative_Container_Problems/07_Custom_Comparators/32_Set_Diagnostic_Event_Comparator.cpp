/*
Problem 32: Custom Comparator for Diagnostic Events
File: 32_Set_Diagnostic_Event_Comparator.cpp

Concepts: Custom Comparator, User-Defined Structures, Multiple Sorting Conditions, std::set.

Problem Statement
Create a diagnostic event management system that stores events in a set.

Requirements
1. Create a DiagnosticEvent structure containing event ID, severity, and timestamp.
2. Sort events by severity in descending order.
3. If severity is equal, sort by timestamp in ascending order.
4. If both severity and timestamp are equal, sort by event ID.
5. Insert multiple diagnostic events.
6. Display all events in the required order.
7. Demonstrate how a set determines uniqueness using its comparator's equivalence relation.
*/

#include <iostream>
#include <set>
#include <string>

// Step 1: Create DiagnosticEvent structure

struct DiagnosticEvent
{
    int eventId;
    int severity;
    std::string timestamp;

    DiagnosticEvent(int id, int eventSeverity, std::string eventTimestamp)
        : eventId(id),
          severity(eventSeverity),
          timestamp(eventTimestamp)
    {
    }
};

// Step 2: Create custom comparator

struct DiagnosticEventComparator
{
    bool operator()(const DiagnosticEvent& a,
                    const DiagnosticEvent& b) const
    {
        // First condition: Higher severity comes first
        if (a.severity != b.severity)
        {
            return a.severity > b.severity;
        }

        // Second condition: Earlier timestamp comes first
        if (a.timestamp != b.timestamp)
        {
            return a.timestamp < b.timestamp;
        }

        // Third condition: Smaller event ID comes first
        return a.eventId < b.eventId;
    }
};

int main()
{
    // Step 3: Create set using custom comparator

    std::set<DiagnosticEvent, DiagnosticEventComparator> events;

    // Step 4: Insert diagnostic events

    events.insert(DiagnosticEvent(101, 5, "2026-12-13 09:30:00"));
    events.insert(DiagnosticEvent(102, 5, "2026-12-13 09:15:00"));
    events.insert(DiagnosticEvent(103, 4, "2026-12-13 08:45:00"));
    events.insert(DiagnosticEvent(104, 5, "2026-12-13 09:15:00"));
    events.insert(DiagnosticEvent(105, 3, "2026-12-13 10:00:00"));
    events.insert(DiagnosticEvent(106, 4, "2026-12-13 08:30:00"));
    events.insert(DiagnosticEvent(107, 5, "2026-12-13 09:45:00"));

    // Step 5: Demonstrate comparator-based uniqueness

    auto result = events.insert(
        DiagnosticEvent(102, 5, "2026-12-13 09:15:00"));

    if (result.second)
    {
        std::cout << "Duplicate event inserted.\n";
    }
    else
    {
        std::cout << "Duplicate event rejected.\n";
    }

    // Step 6: Display all diagnostic events

    std::cout << "\nDiagnostic Events:\n";

    std::cout << "-----------------------------------------------\n";

    for (auto it = events.begin(); it != events.end(); ++it)
    {
        std::cout << "Event ID: " << it->eventId
                  << " | Severity: " << it->severity
                  << " | Timestamp: " << it->timestamp << '\n';
    }

    // Step 7: Display total number of unique events

    std::cout << "\nTotal Unique Events: "
              << events.size() << '\n';

    return 0;
}
/*
Timestamp representation: The program uses the ISO-style YYYY-MM-DD HH:MM:SS format. 
Because the components are written in descending significance 
(year, month, day, hour, minute, second) with fixed-width fields, 
lexicographical string comparison gives chronological ordering.

Expected Output
Duplicate event rejected.

Diagnostic Events:
-----------------------------------------------
Event ID: 102 | Severity: 5 | Timestamp: 2026-12-13 09:15:00
Event ID: 104 | Severity: 5 | Timestamp: 2026-12-13 09:15:00
Event ID: 101 | Severity: 5 | Timestamp: 2026-12-13 09:30:00
Event ID: 107 | Severity: 5 | Timestamp: 2026-12-13 09:45:00
Event ID: 106 | Severity: 4 | Timestamp: 2026-12-13 08:30:00
Event ID: 103 | Severity: 4 | Timestamp: 2026-12-13 08:45:00
Event ID: 105 | Severity: 3 | Timestamp: 2026-12-13 10:00:00

Total Unique Events: 7

--------------------------------------
Understanding the Custom Comparator
This is the most important part of the problem.
struct DiagnosticEventComparator
{
    bool operator()(const DiagnosticEvent& a, const DiagnosticEvent& b) const
    {
        if (a.severity != b.severity)
        {
            return a.severity > b.severity;
        }

        if (a.timestamp != b.timestamp)
        {
            return a.timestamp < b.timestamp;
        }

        return a.eventId < b.eventId;
    }
};

We have three sorting conditions.

--------------------------------------
A. First condition: Severity in descending order
if (a.severity != b.severity)
{
    return a.severity > b.severity;
}

Higher severity must come first.
For example:
Event	Severity
Event A	5
Event B	3

Comparison:
5 > 3

Result: true.

Therefore, Event A comes before Event B.

--------------------------------------
B. Second condition: Timestamp in ascending order
if (a.timestamp != b.timestamp)
{
    return a.timestamp < b.timestamp;
}

This condition executes only when both events have the same severity.

For example:
Event	    Severity	Timestamp
Event A	    5	        09:15
Event B	    5	        09:30

Comparison:
"09:15" < "09:30"

Result: true.

Therefore, the earlier event comes first.


--------------------------------------
C. Third condition: Event ID in ascending order
return a.eventId < b.eventId;

This condition executes only when both severity and timestamp are equal.

For example:
Event	    Severity	Timestamp	Event ID
Event A	    5	        09:15	    102
Event B	    5	        09:15	    104

Comparison:
102 < 104

Result: true.

Therefore, Event A comes first.

--------------------------------------
D. All three conditions together
Priority	Comparison	Ordering
First	    Severity	Descending
Second	    Timestamp	Ascending
Third	    Event ID	Ascending

The comparator checks the next condition only when the previous condition cannot 
distinguish the two events.

--------------------------------------
4. How Does std::set Determine Uniqueness?
This is the most important interview concept in Problem 32.
Many beginners assume that std::set checks whether two objects are identical using ==.
That is not how std::set determines uniqueness.
It uses the comparator to determine whether two elements are equivalent.

The equivalence condition is:
!compare(a, b) && !compare(b, a)


In simple words:
Two objects are considered equivalent when:
- A does not come before B.
- B does not come before A.

Let's understand this with our diagnostic events.
Case 1: All three fields are identical
DiagnosticEvent event1(102, 5, "2026-12-13 09:15:00");
DiagnosticEvent event2(102, 5, "2026-12-13 09:15:00");

Both events have:
- Same event ID.
- Same severity.
- Same timestamp.

Comparisons:
compare(event1, event2); // false
compare(event2, event1); // false

Therefore:
!false && !false

Result: true.
Equivalent — duplicate rejected
The second event is not inserted into the set.


Case 2: Same severity and timestamp, different event ID
DiagnosticEvent event1(102, 5, "2026-12-13 09:15:00");
DiagnosticEvent event2(104, 5, "2026-12-13 09:15:00");

The first two conditions are equal, so the comparator checks the event ID.
102 < 104

Result: true.

The reverse comparison:
104 < 102

Result: false.

Therefore, these events are not equivalent.
Not equivalent — both accepted

--------------------------------------
Case 3: Same event ID but different timestamp
DiagnosticEvent event1(102, 5, "2026-12-13 09:15:00");
DiagnosticEvent event2(102, 5, "2026-12-13 09:30:00");

The severity is equal, so timestamp is compared.
The timestamps differ, so the earlier timestamp comes first.

Both events can be stored.
Remember: In this comparator, two events are considered equivalent only when all three fields 
are equal.

--------------------------------------
5. Understanding insert() Return Value
Look at this statement:
auto result = events.insert(DiagnosticEvent(102, 5, "2026-12-13 09:15:00"));

For std::set, insert() returns:
std::pair<iterator, bool>

Member	Meaning
result.first	Iterator to the inserted element or equivalent existing element
result.second	true if insertion succeeded; otherwise false

Example:
if (result.second)
{
    std::cout << "Inserted";
}
else
{
    std::cout << "Duplicate rejected";
}

This is useful when you need to know whether an event was successfully registered.

--------------------------------------
6. Demonstrating Strict Weak Ordering
Our comparator must satisfy four important properties.
Property	                Meaning	                                                    Our comparator
Irreflexivity	            An event cannot come before itself	                        Satisfied
Asymmetry	                If A comes before B, B cannot come before A	                Satisfied
Transitivity	            If A comes before B and B before C, A must come before C	Satisfied
Transitivity of equivalence	Equivalence must be consistent across elements	            Satisfied

For example, consider:
Event A: Severity 5, Time 09:15, ID 102
Event B: Severity 5, Time 09:30, ID 101
Event C: Severity 4, Time 08:30, ID 103

The ordering is:
A → B → C

- A comes before B because 09:15 is earlier than 09:30.
- B comes before C because severity 5 is higher than severity 4.
- A also comes before C because severity 5 is higher than severity 4.
This is consistent ordering.

--------------------------------------
7. Requirement Verification
Requirement	                                            Implementation
1. Structure with event ID, severity and timestamp	    struct DiagnosticEvent
2. Severity descending	                                a.severity > b.severity
3. Timestamp ascending for equal severity	            a.timestamp < b.timestamp
4. Event ID ascending when both are equal	            a.eventId < b.eventId
5. Insert multiple events	                            events.insert()
6. Display in required order	                        Iterate through the set
7. Demonstrate comparator-based uniqueness	            !compare(a,b) && !compare(b,a) and duplicate insertion


--------------------------------------
8. Time Complexity
Let n be the number of diagnostic events.
Operation	                    Time complexity
Insert one event	            O(log n × L)
Insert n events	                O(n log n × L)
Display all events	            O(n) iterations
Compare two events	            O(L) worst case

Here, L represents the timestamp comparison length. 
The integer comparisons take O(1), while comparing timestamps takes time proportional to 
their string length.

--------------------------------------
1. Why do we need a custom comparator for diagnostic events?
Because we need to sort user-defined objects using three different conditions: 
severity, timestamp and event ID.

2. Why do we use > for severity and < for timestamp?
- > sorts severity in descending order.
- < sorts timestamps in ascending order.

3. How does std::set determine whether two objects are duplicates?
It checks comparator equivalence:
!compare(a, b) && !compare(b, a)


4. What happens if two events have the same severity and timestamp but different IDs?
Both are inserted because the event ID comparison distinguishes them.

5. What happens if all three fields are identical?
The comparator considers the events equivalent, so the second insertion is rejected.

6. Does std::set require an overloaded operator== for this problem?
No. It uses the supplied comparator to determine ordering and equivalence.

7. What is strict weak ordering?
It is a set of rules that ensures the comparator produces a consistent ordering without 
contradictions.

8. Can we use std::multiset instead?
Yes. A multiset can store multiple comparator-equivalent events. 
However, this problem specifically requires std::set, so equivalent events are rejected.

10. Important Learning Point: Problems 28–32
Problem	Container	            Main comparator concept
28	    set<int>	            Descending integer order
29	    set<Employee>	        Salary descending, ID ascending
30	    multimap	            Product price descending
31	    set<string>	            String length ascending, alphabetical tie-breaker
32	    set<DiagnosticEvent>	Severity descending, timestamp ascending, ID ascending

Key interview takeaway: A custom comparator does two jobs in an ordered associative container:
1. Determines the order in which elements are stored.
2. Determines whether two elements are equivalent.
This second responsibility is particularly important when using std::set and std::map.
*/