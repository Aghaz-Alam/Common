/*
Problem 24: Find the Starting Node of a Loop
File: 24_Linked_List_Loop_Starting_Node.cpp

Concepts: Floyd's Cycle Detection, Two-Pointer Technique, Cycle Entry Point.

Problem Statement

Find the node where a cycle begins in a singly linked list.

Requirements
1. Create a singly linked list containing a loop.
2. Detect the loop using slow and fast pointers.
3. After the pointers meet, move one pointer back to the head.
4. Move both pointers one step at a time.
5. Identify the node where both pointers meet again.
6. Display the starting node's value.
7. Handle a list without a cycle.
*/