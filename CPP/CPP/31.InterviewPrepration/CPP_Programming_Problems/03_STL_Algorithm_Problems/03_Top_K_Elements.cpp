//Problem 2: Find the Top K Elements
/*
Concepts: STL Algorithms, partial_sort(), nth_element(), Sorting and Optimization.

Problem Statement
You are processing sensor readings from an automotive system.
Your task is to identify the three highest sensor readings without sorting the entire vector unnecessarily.

Input
std::vector<int> readings = { 45, 90, 23, 78, 95, 67, 89, 34, 99, 56};
int K = 3;


Requirements
1. Find the three largest elements.
2. Avoid sorting the entire vector unless necessary.
3. Print the top three elements in descending order.
4. Try solving the problem using:
   - `std::partial_sort()`
   - `std::nth_element()` followed by sorting the selected elements.


Question 2: Find the top K elements
Given a vector of sensor readings:
std::vector<int> readings = {
45, 90, 23, 78, 95, 67, 89, 34, 99, 56
};
 
int K = 3;
 
Requirements:
1. Find the three largest elements.
2. Do not sort the entire vector unless necessary.
3. Print the top three elements in descending order.
*/
#include <iostream>
#include <vector>
#include <algorithm>

int main(){
    std::vector<int> readings = { 45, 90, 23, 78, 95, 67, 89, 34, 99, 56};

    int K = 3;

    // Find the K largest elements
    std::partial_sort(readings.begin(), readings.begin() + K, readings.end(), std::greater<int>());
    // Print them in descending order
    std::cout << "Top 3 Sensor Readings:\n";
    for (int i = 0; i < K; ++i) {
        std::cout << readings[i] << '\n';
    }

    return 0;
}
/*
Expected Output
Top 3 Sensor Readings:
99
95
90

Interview Discussion
- What is the difference between `sort()` and `partial_sort()`?
Ans: `sort()` sorts the entire range of elements, while `partial_sort()` 
only sorts a specified portion of the range, leaving the rest of the elements 
in an unspecified order. 
This can be more efficient when you only need a subset of sorted elements.

- What does `nth_element()` do?
Ans: `nth_element()` rearranges the elements in such a way that the element at the 
nth position is the one that would be in that position if the entire range were sorted. 
All elements before it are less than or equal to it, and all elements after it are greater 
than or equal to it. 
It does not fully sort the range, making it more efficient for finding specific order statistics.

- How can we find the top K elements without sorting the entire vector?
Ans: We can use `std::partial_sort()` to sort only the first K elements, or we can use 
`std::nth_element()` to partition the vector around the Kth largest element

- Why is `nth_element()` generally faster than sorting the entire vector?
Ans: `nth_element()` is generally faster than sorting the entire vector because it 
only rearranges the elements to ensure that the nth element is in its correct position, 
without fully sorting the rest of the elements. 
This reduces the number of comparisons and swaps needed, leading to better performance, 
especially for large datasets.

- What is the time complexity of these approaches?
Ans: The time complexity of `std::partial_sort()` is O(N log K), where N is the total number 
of elements and K is the number of elements to sort. 
The time complexity of `std::nth_element()` is O(N) on average, making it more efficient 
for finding the top K elements without fully sorting the vector.

- Which approach would you choose when K is very small compared with N?
Ans: When K is very small compared with N, `std::nth_element()` is generally the preferred 
approach because it has a linear average time complexity of O(N), making it more efficient 
than `std::partial_sort()`, which has a time complexity of O(N log K). 
This allows for faster identification of the top K elements without the overhead of sorting 
a larger portion of the vector.
*/

