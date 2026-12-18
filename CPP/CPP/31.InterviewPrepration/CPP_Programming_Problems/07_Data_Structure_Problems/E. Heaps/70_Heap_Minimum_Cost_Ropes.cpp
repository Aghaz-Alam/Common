/*
Problem 70: Minimum Cost to Connect Ropes
File: 70_Heap_Minimum_Cost_Ropes.cpp

Concepts: Min Heap, Greedy Algorithm, Priority Queue.

Problem Statement

Find the minimum cost required to connect multiple ropes into one rope.

Requirements
1. Create an array containing rope lengths.
2. Insert all rope lengths into a min heap.
3. Extract the two smallest ropes.
4. Add their lengths to calculate the connection cost.
5. Insert the combined rope back into the heap.
6. Repeat until only one rope remains.
7. Display the total minimum cost.
*/