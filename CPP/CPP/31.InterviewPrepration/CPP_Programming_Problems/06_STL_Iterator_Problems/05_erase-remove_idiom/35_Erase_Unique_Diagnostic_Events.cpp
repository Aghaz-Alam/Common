/*
Problem 35: Remove Duplicate Diagnostic Events
File: 35_Erase_Unique_Diagnostic_Events.cpp

Concepts: std::sort(), std::unique(), Custom Predicates, User-Defined Structures.

Problem Statement

Remove duplicate diagnostic events based on event ID.

Requirements
1. Create a DiagnosticEvent structure containing event ID and severity.
2. Create a vector containing duplicate event IDs.
3. Sort the records by event ID.
4. Use std::unique() with a custom predicate comparing event IDs.
5. Erase duplicate records.
6. Display the remaining diagnostic events.
7. Explain why a custom predicate is required for this structure in C++14.
Important: If duplicate IDs have different severities, define which record should be retained. For this problem, retain the event with the highest severity.
*/