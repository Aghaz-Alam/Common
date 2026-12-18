/*
Problem 32: Remove Duplicate Elements
File: 32_Erase_Unique_Duplicates.cpp

Concepts: std::sort(), std::unique(), erase(), Duplicate Removal.

Problem Statement

Remove duplicate elements from a vector using the erase-unique idiom.

Requirements
1. Create a vector containing duplicate integers.
2. Sort the vector.
3. Use std::unique() to move consecutive duplicates to the logical end.
4. Capture the returned iterator.
5. Use erase() to remove the redundant elements.
6. Display the unique sorted values.
7. Explain why sorting is necessary when duplicates are not already adjacent.
*/