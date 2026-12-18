/*
Problem 27: Find Elements Within a Range
File: 27_Multiset_Range_Search.cpp

Concepts: std::multiset, lower_bound(), upper_bound(), equal_range().

Problem Statement
Find all sensor readings that fall within a specified range.

Requirements
1. Store sensor readings in a multiset.
2. Accept minimum and maximum reading values.
3. Use lower_bound() to find the starting position.
4. Use upper_bound() to find the ending position.
5. Display all readings within the specified range.
6. Include duplicate readings in the result.
*/

#include <iostream>
#include <set>

int main()
{
    // Step 1: Create a multiset
    std::multiset<int> sensorReadings;

    // Step 2: Insert sensor readings
    sensorReadings.insert(10);
    sensorReadings.insert(20);
    sensorReadings.insert(30);
    sensorReadings.insert(20);
    sensorReadings.insert(40);
    sensorReadings.insert(50);
    sensorReadings.insert(30);
    sensorReadings.insert(60);
    sensorReadings.insert(40);
    sensorReadings.insert(70);

    // Step 3: Display all sensor readings
    std::cout << "All Sensor Readings:\n";
    for (auto it = sensorReadings.begin(); it != sensorReadings.end(); ++it)
    {
        std::cout << *it << " ";
    }
    std::cout << '\n';

    // Step 4: Accept minimum and maximum values
    int minimumReading;
    int maximumReading;

    std::cout << "\nEnter minimum reading: ";
    std::cin >> minimumReading;

    std::cout << "Enter maximum reading: ";
    std::cin >> maximumReading;

    // Step 5: Validate the range
    if (minimumReading > maximumReading)
    {
        std::cout << "Invalid range. Minimum cannot " << "be greater than maximum.\n";
        return 0;
    }

    // Step 6: Find the starting and ending positions
    auto startIt = sensorReadings.lower_bound(minimumReading);
    auto endIt = sensorReadings.upper_bound(maximumReading);

    // Step 7: Display readings within the specified range
    std::cout << "\nSensor Readings between " << minimumReading << " and " << maximumReading << ":\n";
    if (startIt == endIt)
    {
        std::cout << "No readings found within the specified range.\n";
    }
    else
    {
        for (auto it = startIt; it != endIt; ++it)
        {
            std::cout << *it << " ";
        }
        std::cout << '\n';
    }
    return 0;
}
/*
Expected Output
Example 1: Range from 20 to 40
All Sensor Readings:
10 20 20 30 30 40 40 50 60 70

Enter minimum reading: 20
Enter maximum reading: 40

Sensor Readings between 20 and 40:
20 20 30 30 40 40


Example 2: Range from 25 to 45
All Sensor Readings:
10 20 20 30 30 40 40 50 60 70

Enter minimum reading: 25
Enter maximum reading: 45

Sensor Readings between 25 and 45:
30 30 40 40


Example 3: No matching readings
All Sensor Readings:
10 20 20 30 30 40 40 50 60 70

Enter minimum reading: 75
Enter maximum reading: 90

Sensor Readings between 75 and 90:
No readings found within the specified range.


---------------------------------
Understanding lower_bound() and upper_bound()
This is the most important concept in this problem.

Consider the following multiset:
10 20 20 30 30 40 40 50 60 70

Suppose we want readings between 20 and 40, including both boundaries.


---------------------------------
A. lower_bound() — Find the starting position
auto startIt = sensorReadings.lower_bound(20);

lower_bound(20) returns an iterator pointing to the first element that is greater than or equal to 20.
Sorted sensor readings
10 20 20 30 30 40 40 50 60 70

lower_bound(20) starts at the first 20

It does not skip duplicate values. It points to the first occurrence of 20.

---------------------------------
B. upper_bound() — Find the ending position
auto endIt = sensorReadings.upper_bound(40);

upper_bound(40) returns an iterator pointing to the first element strictly greater than 40.

Sorted sensor readings
10 20 20 30 30 40 40 50 60 70

upper_bound(40) points to 50
The iterator points to 50, but 50 is not included in the selected range.

---------------------------------
C. Display the selected range
for (auto it = startIt; it != endIt; ++it)
{
    std::cout << *it << " ";
}

The loop starts at the first 20 and stops before 50.

Therefore, the result is:
20 20 30 30 40 40

Both boundaries are included.

---------------------------------
*/