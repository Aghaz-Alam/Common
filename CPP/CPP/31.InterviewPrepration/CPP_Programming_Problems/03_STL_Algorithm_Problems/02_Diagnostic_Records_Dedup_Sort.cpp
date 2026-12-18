//Problem 1: Remove Duplicates and Sort Diagnostic Records
/*
Concepts: Structures, Custom Comparators, sort(), unique(), erase(), STL Algorithms.

Problem Statement
You are working on an automotive diagnostic system that receives multiple diagnostic events.
Each event contains an event ID and its severity level.
Your task is to remove duplicate events based on `eventId` and sort the remaining events according to their severity.

Question 1: Remove duplicates and sort records
You are given a vector of diagnostic events:
struct DiagnosticEvent{
   int eventId;
   int severity;
};
std::vector<DiagnosticEvent> events = {
 {101, 3}, {102, 5}, {101, 3}, {103, 2}, {104, 5}, {102, 5}, {105, 4}
};

Requirements:
 1. Remove duplicate events based on eventId.
 2. Sort the remaining events by severity in descending order.
 3. If two events have the same severity, sort by eventId ascending.
 4. Print the final vector
*/


#include <iostream>
#include <vector>
#include <algorithm>
struct DiagnosticEvent{
    int eventId;
    int severity;
};

int main(){
    std::vector<DiagnosticEvent> events = {
        {101, 3},
        {102, 5},
        {101, 3},
        {103, 2},
        {104, 5},
        {102, 5},
        {105, 4}
    };

    // Step 1: Sort by eventId
    // This brings duplicate eventIds together.
    std::sort(events.begin(), events.end(),
        [](const DiagnosticEvent& a, const DiagnosticEvent& b)
        {
            return a.eventId < b.eventId;
        });

    // Step 2: Remove duplicates based on eventId
    auto newEnd = std::unique(
        events.begin(),
        events.end(),
        [](const DiagnosticEvent& a, const DiagnosticEvent& b)
        {
            return a.eventId == b.eventId;
        });

    // Physically remove duplicate elements
    events.erase(newEnd, events.end());

    // Step 3: Sort by severity descending.
    // If severity is equal, sort by eventId ascending.
    std::sort(events.begin(), events.end(),
        [](const DiagnosticEvent& a, const DiagnosticEvent& b)
        {
            if (a.severity != b.severity)
                return a.severity > b.severity;

            return a.eventId < b.eventId;
        });

    // Step 4: Display final diagnostic records
    std::cout << "Final Diagnostic Events:\n";
    for (const auto& event : events){
        std::cout << "Event ID: " << event.eventId<< " | Severity: " << event.severity<< '\n';
    }

    return 0;
}
/*
Expected Output
Final Diagnostic Events:
Event ID: 102 | Severity: 5
Event ID: 104 | Severity: 5
Event ID: 105 | Severity: 4
Event ID: 101 | Severity: 3
Event ID: 103 | Severity: 2

Interview Discussion
- How do we remove duplicates based on a structure member?
Ans: We can remove duplicates based on a structure member by first sorting the vector based on that member and then using `std::unique()` with a custom comparator that compares the specific member. After calling `std::unique()`, we can erase the redundant elements from the vector.

- Can `std::unique()` directly compare structures?
Ans: No, `std::unique()` cannot directly compare structures. It requires a custom comparator to compare the specific members of the structure.

- What is a custom comparator?
Ans: A custom comparator is a function or lambda expression that defines the comparison logic for sorting or other operations on elements of a container.

- What is the difference between `sort()` and `stable_sort()`?
Ans: The main difference is that `stable_sort()` maintains the relative order of elements that are equal according to the comparison criteria, while `sort()` does not guarantee this stability.            

- Why must duplicate removal and sorting be designed carefully?
Ans: Duplicate removal and sorting must be designed carefully to ensure that the correct elements are retained and that the final order of elements meets the specified criteria. Incorrect implementation can lead to loss of important data or incorrect ordering, which can affect the functionality of the system relying on this data.
*/

