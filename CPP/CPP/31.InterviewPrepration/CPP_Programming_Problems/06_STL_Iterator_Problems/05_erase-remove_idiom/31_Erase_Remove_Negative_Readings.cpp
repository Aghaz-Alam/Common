/*
Problem 31: Remove Negative Sensor Readings
File: 31_Erase_Remove_Negative_Readings.cpp

Concepts: std::remove_if(), Lambda Predicates, Erase-Remove Idiom.

Problem Statement

Remove invalid negative sensor readings from a vector.

Requirements
1. Create a vector containing positive, zero, and negative sensor readings.
2. Use std::remove_if() to identify negative readings.
3. Remove the invalid values using erase().
4. Display the valid sensor readings.
5. Count how many readings were removed.
6. Handle the case where all readings are invalid.
*/