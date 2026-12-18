//Problem 3: Process and Transform ECU Temperature Readings
/*
Concepts: STL Algorithms, Lambda Expressions, std::transform(), std::accumulate(), std::copy_if(), std::max_element().

Problem Statement
You are developing an ECU temperature monitoring application.
The system receives temperature readings in Celsius. 
You must process the readings, convert them into Fahrenheit, calculate the average, 
filter high-temperature readings and identify the maximum temperature.

Question 3: Process and transform data
Given the following ECU temperature readings:
std::vector<int> temperatures = { 25, 30, 35, 40, 45, 50 };
Requirements:
1. Convert Celsius values into Fahrenheit using std::transform().
2. Calculate the average temperature using std::accumulate().
3. Find all temperatures greater than 35 using std::copy_if().
4. Find the maximum temperature using std::max_element().
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

int main(){
    std::vector<int> temperatures = { 25, 30, 35, 40, 45, 50 };
    // Display original temperatures
    std::cout << "Original Temperatures (Celsius):\n";
    for (const auto& temp : temperatures) {
        std::cout << temp << " ";
    }
    std::cout << std::endl;

    std::vector<double> fahrenheit;

    // Task 1: Convert Celsius to Fahrenheit
    // using std::transform()
    std::transform(temperatures.begin(), temperatures.end(), std::back_inserter(fahrenheit), [](int celsius) {
        return (celsius * 9.0 / 5.0) + 32;
    });
    cout << "\nConverted Temperatures (Fahrenheit):\n";
    for (const auto& temp : fahrenheit) {
        std::cout << temp << " ";
    }
    std::cout << std::endl;
    // Task 2: Calculate average using
    // std::accumulate()
    double average = std::accumulate(temperatures.begin(), temperatures.end(), 0.0) / temperatures.size();

    // Task 3: Filter temperatures > 35
    // using std::copy_if()
    std::vector<int> highTemperatures;
    std::copy_if(temperatures.begin(), temperatures.end(), std::back_inserter(highTemperatures), [](int temp) {
        return temp > 35;
    });

    // Task 4: Find maximum temperature
    // using std::max_element()
    auto maxElement = std::max_element(temperatures.begin(), temperatures.end());
    cout << "\nAverage Temperature: " << average << " C\n";
    cout << "\nTemperatures Greater Than 35 C:\n";
    for (const auto& temp : highTemperatures) {
        std::cout << temp << " ";
    }
    std::cout << std::endl;
    if (maxElement != temperatures.end()) {
        std::cout << "\nMaximum Temperature: " << *maxElement << " C\n";
    } else {
        std::cout << "\nNo temperatures available to find maximum.\n";
    }
    return 0;
}
/*
Expected Output
Original Temperatures (Celsius):
25 30 35 40 45 50

Converted Temperatures (Fahrenheit):
77 86 95 104 113 122

Average Temperature: 37.5 C

Temperatures Greater Than 35 C:
40 45 50

Maximum Temperature: 50 C

Interview Discussion
- What is the purpose of `std::transform()`?
- How does `std::accumulate()` calculate a sum?
- What is the role of a lambda expression inside `std::transform()`?
- What is the difference between `std::find_if()` and `std::copy_if()`?
- What does `std::max_element()` return?
- What is the time complexity of these algorithms?


Evaluation Criteria
1. Conceptual Understanding - Does the candidate understand the underlying C++ concepts?
2. Code Quality - Is the implementation readable, structured and maintainable?
3. STL Knowledge - Can the candidate select the appropriate STL containers and algorithms?
4. Memory Management - Does the candidate understand ownership, lifetime and resource management?
5. Problem Solving - Can the candidate choose an efficient approach?
6. Edge Case Handling - Does the implementation handle empty containers, duplicate values and invalid operations?

Final Challenge
For every problem, be prepared to explain:
- Why did you choose this approach?
- How does the code work internally?
- What is its time and space complexity?
- What happens in edge cases?
- Can you implement the same solution using a different approach?

Important: Do not focus only on getting the expected output. 
Understand the logic, STL operations, object lifetime, memory ownership and complexity behind every solution.
*/