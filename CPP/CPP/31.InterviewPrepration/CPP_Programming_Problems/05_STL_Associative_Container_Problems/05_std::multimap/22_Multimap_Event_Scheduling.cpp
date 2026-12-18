/*
Problem 22: Event Scheduling System
File: 22_Multimap_Event_Scheduling.cpp

Concepts: std::multimap, Duplicate Keys, Sorted Keys, Iteration.

Problem Statement
Create an event scheduling system where multiple events can occur at the same time.

Requirements
1. Store event time as the key and event name as the value.
2. Insert multiple events at identical times.
3. Display events in ascending order of event time.
4. Search for events scheduled at a particular time.
5. Display all events within a given time range.
6. Remove events associated with a specified time.
*/

#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <iomanip>

int main()
{
    // Step 1: Create a multimap
    // Key   -> Event time (HHMM format)
    // Value -> Event name

    std::multimap<int, std::string> events;

    // Step 2: Insert events

    events.insert(std::make_pair(930, "Team Meeting"));
    events.insert(std::make_pair(1000, "Project Discussion"));
    events.insert(std::make_pair(930, "Daily Standup"));
    events.insert(std::make_pair(1100, "Client Meeting"));
    events.insert(std::make_pair(1000, "Code Review"));
    events.insert(std::make_pair(1200, "Lunch Break"));
    events.insert(std::make_pair(930, "Sprint Planning"));
    events.insert(std::make_pair(1400, "Technical Training"));

    // Step 3: Display all events in ascending order of time

    std::cout << "All Scheduled Events:\n";

    for (auto it = events.begin(); it != events.end(); ++it)
    {
        std::cout << std::setfill('0') << std::setw(4)
                  << it->first << " - "
                  << it->second << '\n';
    }

    // Step 4: Search events scheduled at a particular time

    int searchTime = 930;

    std::cout << "\nEvents scheduled at ";

    std::cout << std::setfill('0') << std::setw(4)
              << searchTime << ":\n";

    auto searchIt = events.find(searchTime);

    if (searchIt != events.end())
    {
        auto range = events.equal_range(searchTime);

        for (auto it = range.first; it != range.second; ++it)
        {
            std::cout << it->second << '\n';
        }
    }
    else
    {
        std::cout << "No events found at this time.\n";
    }

    // Step 5: Display events within a given time range

    int startTime = 930;
    int endTime = 1100;

    std::cout << "\nEvents between ";

    std::cout << std::setfill('0') << std::setw(4)
              << startTime << " and ";

    std::cout << std::setfill('0') << std::setw(4)
              << endTime << ":\n";

    for (auto it = events.lower_bound(startTime);
         it != events.upper_bound(endTime); ++it)
    {
        std::cout << std::setfill('0') << std::setw(4)
                  << it->first << " - "
                  << it->second << '\n';
    }

    // Step 6: Remove all events associated with a specified time

    int removeTime = 1000;

    std::cout << "\nRemoving events scheduled at ";

    std::cout << std::setfill('0') << std::setw(4)
              << removeTime << '\n';

    std::size_t removedCount = events.erase(removeTime);

    std::cout << "Total events removed: "
              << removedCount << '\n';

    // Step 7: Display remaining events

    std::cout << "\nRemaining Scheduled Events:\n";

    for (auto it = events.begin(); it != events.end(); ++it)
    {
        std::cout << std::setfill('0') << std::setw(4)
                  << it->first << " - "
                  << it->second << '\n';
    }

    return 0;
}
/*
Expected Output
All Scheduled Events:
0930 - Team Meeting
0930 - Daily Standup
0930 - Sprint Planning
1000 - Project Discussion
1000 - Code Review
1100 - Client Meeting
1200 - Lunch Break
1400 - Technical Training

Events scheduled at 0930:
Team Meeting
Daily Standup
Sprint Planning

Events between 0930 and 1100:
0930 - Team Meeting
0930 - Daily Standup
0930 - Sprint Planning
1000 - Project Discussion
1000 - Code Review
1100 - Client Meeting

Removing events scheduled at 1000
Total events removed: 2

Remaining Scheduled Events:
0930 - Team Meeting
0930 - Daily Standup
0930 - Sprint Planning
1100 - Client Meeting
1200 - Lunch Break
1400 - Technical Training

Note: The event times are sorted in ascending order. 
The order of events sharing an identical key is not guaranteed to reflect insertion order.

-------------------------

A. Why use multimap?
std::multimap<int, std::string> events;
A normal map allows only one value for each unique key.
But in an event scheduling system, multiple events can happen at the same time.

For example:
events.insert(std::make_pair(930, "Team Meeting"));
events.insert(std::make_pair(930, "Daily Standup"));
events.insert(std::make_pair(930, "Sprint Planning"));

All three events have the same key 930.
A multimap accepts all three records and automatically sorts records by event time.

-------------------------------------
B. Display events in ascending order
for (auto it = events.begin(); it != events.end(); ++it)
{
    std::cout << it->first << " - " << it->second << '\n';
}

- begin() returns an iterator to the first element.
- end() represents the position after the last element.
- it->first accesses the event time.
- it->second accesses the event name.
- ++it moves to the next record.
Because multimap sorts keys, events are displayed in ascending order of time.

-------------------------------------
C. Search events using find() and equal_range()
auto searchIt = events.find(930);

find() checks whether an event exists at the specified time.
However, find() returns only one matching element.

To display all events at that time:
auto range = events.equal_range(930);

for (auto it = range.first; it != range.second; ++it)
{
    std::cout << it->second << '\n';
}

equal_range() gives the complete range of events associated with the specified time.


--------------------------------
D. Display events within a time range
This is an important additional operation.
for (auto it = events.lower_bound(930);
     it != events.upper_bound(1100); ++it)
{
    std::cout << it->first << " - " << it->second << '\n';
}


Two important functions are used here:
Function	        Purpose
lower_bound(930)	Returns the first element whose key is greater than or equal to 930.
upper_bound(1100)	Returns the first element whose key is greater than 1100.

Therefore, the loop includes:
- Events at 09:30.
- Events at 10:00.
- Events at 11:00.
Both the starting and ending times are included.

Remember: lower_bound() and upper_bound() are especially useful when working with sorted 
associative containers such as map, multimap, set, and multiset.

E. Remove events using erase()
std::size_t removedCount = events.erase(1000);

This removes every event whose key is 1000.
Since two events are scheduled at 10:00, removedCount returns 2.

-------------------------------

1. Why is multimap suitable for event scheduling?
Because multiple events can have the same scheduled time, 
and multimap allows duplicate keys while maintaining sorted key order.

2. What is the difference between lower_bound() and upper_bound()?
- lower_bound(key) returns the first element with a key greater than or equal to the given key.
- upper_bound(key) returns the first element with a key strictly greater than the given key.

3. How do you include both endpoints in a time range?
Use lower_bound(startTime) and upper_bound(endTime) as the beginning and ending iterators.

4. Can find() retrieve all events at a particular time?
No. It returns one matching element. Use equal_range() to retrieve all matching events.

5. What happens if no event exists at the specified time?
find() returns end(), and equal_range() returns an empty range.

6. Does erase(time) remove one event or all events at that time?
It removes all events associated with that key.
*/