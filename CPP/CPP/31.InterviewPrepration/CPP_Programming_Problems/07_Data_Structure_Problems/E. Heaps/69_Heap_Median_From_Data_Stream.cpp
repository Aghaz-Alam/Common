/*
Problem 69: Find Median from a Data Stream
File: 69_Heap_Median_From_Data_Stream.cpp

Concepts: Two Heaps, Max Heap, Min Heap, Running Median.

Problem Statement

Design a system that calculates the median whenever a new integer is inserted into a data stream.

Requirements
1. Maintain a max heap for the lower half of values.
2. Maintain a min heap for the upper half.
3. Insert incoming elements into the appropriate heap.
4. Balance the heap sizes.
5. Calculate the median after every insertion.
6. Handle both odd and even numbers of elements.
7. Display the running median.
*/