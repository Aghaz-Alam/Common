/*
Problem 25: Find the Median of Sensor Readings
File: 25_Multiset_Median_Sensor_Readings.cpp

Concepts: std::multiset, Sorted Elements, Iterators, Median Calculation.

Problem Statement
Calculate the median of sensor readings using std::multiset.

Requirements
1. Insert sensor readings into a multiset.
2. Allow duplicate values.
3. Find the middle element when the number of readings is odd.
4. Calculate the average of the two middle elements when the number of readings is even.
5. Handle an empty collection.
6. Display the median.
*/

#include <iostream>
#include <set>
#include <iterator>

int main()
{
    // Step 1: Create a multiset

    std::multiset<int> sensorReadings;

    // Step 2: Insert sensor readings
    sensorReadings.insert(30);
    sensorReadings.insert(10);
    sensorReadings.insert(50);
    sensorReadings.insert(20);
    sensorReadings.insert(40);
    sensorReadings.insert(30);

    // Step 3: Display sorted sensor readings
    std::cout << "Sensor Readings:\n";
    for (auto it = sensorReadings.begin();it != sensorReadings.end(); ++it)
    {
        std::cout << *it << " ";
    }

    std::cout << '\n';

    // Step 4: Check whether the collection is empty
    if (sensorReadings.empty())
    {
        std::cout << "\nNo sensor readings available. " << "Median cannot be calculated.\n";
    }
    else
    {
        // Step 5: Calculate median

        std::size_t n = sensorReadings.size();

        auto it = sensorReadings.begin();

        if (n % 2 != 0)
        {
            // Odd number of elements
            // Move iterator to the middle element
            std::advance(it, n / 2);
            double median = *it;
            std::cout << "\nMedian: " << median << '\n';
        }
        else
        {
            // Even number of elements
            // Find the two middle elements
            std::advance(it, n / 2 - 1);
            int firstMiddle = *it;
            ++it;
            int secondMiddle = *it;
            double median = (static_cast<double>(firstMiddle) + secondMiddle) / 2.0;

            std::cout << "\nFirst Middle Element: " << firstMiddle << '\n';

            std::cout << "Second Middle Element: " << secondMiddle << '\n';

            std::cout << "Median: " << median << '\n';
        }
    }

    return 0;
}
/*
Expected Output
Sensor Readings:
10 20 30 30 40 50

First Middle Element: 30
Second Middle Element: 30
Median: 30


There are six readings, so the number of elements is even. 
The two middle elements are at positions 3 and 4 (one-based), both containing 30.

---------------------------------------------------------

A. Check whether the collection is empty
if (sensorReadings.empty())

empty() returns:
- true if there are no elements.
- false if at least one element exists.
We must check this before calculating the median because an empty collection has no middle element.

----------------------------
B. Find the number of readings
std::size_t n = sensorReadings.size();

size() returns the total number of elements, including duplicates.

For example:
10 20 30 30 40 50

The size is 6, not 5.

-----------------------------
C. Move to the middle element
auto it = sensorReadings.begin();
std::advance(it, n / 2);

begin() points to the first element.
std::advance() moves the iterator forward.

For five elements:
10 20 30 40 50

Moving two positions from begin() takes us to 30.

----------------------------
D. Why use static_cast<double>()?
double median = (static_cast<double>(firstMiddle) + secondMiddle) / 2.0;

Suppose the two middle elements are:
20 and 30

The correct median is 25.0.

If we perform integer division:
(20 + 30) / 2

The result is 25.

But consider:
(20 + 21) / 2

Integer division produces 20, whereas the correct median is 20.5.
Using static_cast<double>() ensures floating-point division and preserves decimal results.
*/