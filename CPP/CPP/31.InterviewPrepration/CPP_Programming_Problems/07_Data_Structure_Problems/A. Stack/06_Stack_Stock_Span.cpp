/*
Problem 6: Stock Span Problem
File: 06_Stack_Stock_Span.cpp

Concepts: Stack, Monotonic Stack, Stock Prices, Previous Greater Element.

Problem Statement

Calculate the stock span for each day's stock price.

Requirements
1. Create an array containing daily stock prices.
2. For every day, calculate the number of consecutive previous days whose prices were less than or equal to the current price.
3. Use a stack to store relevant indices.
4. Remove indices whose prices are less than or equal to the current price.
5. Store the calculated span.
6. Display the span for every day.
*/