/*
Problem 52: Generic Type Conversion
File: 52_Generic_Type_Conversion.cpp
Concepts: Type traits, std::enable_if, SFINAE.

Problem Statement
Create a generic conversion utility that enables conversion only for supported types.

Requirements:
1. Create a function template with suitable type constraints.
2. Use std::enable_if or an equivalent C++20 constraint.
3. Restrict conversion to appropriate arithmetic types.
4. Test valid and invalid conversions.
5. Compare SFINAE with concepts.
*/