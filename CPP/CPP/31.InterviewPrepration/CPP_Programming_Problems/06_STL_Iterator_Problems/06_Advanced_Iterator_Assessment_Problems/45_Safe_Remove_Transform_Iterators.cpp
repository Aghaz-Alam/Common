/*
Problem 45: Safe Iterator-Based Removal and Transformation
File: 45_Safe_Remove_Transform_Iterators.cpp

Concepts: Iterator Invalidation, std::remove_if(), std::transform(), Lambda Expressions.

Problem Statement

Process a collection of sensor readings by removing invalid values and transforming valid readings.

Requirements
1. Create a vector containing positive, zero, and negative readings.
2. Remove negative values using std::remove_if().
3. Use erase() to remove invalid values.
4. Convert remaining Celsius readings to Fahrenheit using std::transform().
5. Store transformed values in another vector using std::back_inserter().
6. Display both the valid Celsius readings and Fahrenheit readings.
*/