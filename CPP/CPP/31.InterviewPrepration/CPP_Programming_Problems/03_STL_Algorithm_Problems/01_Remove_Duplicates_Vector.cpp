//Problem 1: Remove Duplicate Elements from a Vector
/*
Concepts: STL Vector, sort(), unique(), erase(), Time Complexity.

Problem Statement
Given a vector containing duplicate integer elements, remove all duplicate elements and 
print only the unique values in ascending order.

Input
std::vector<int> v ={10, 20, 10, 30, 20, 40, 50, 30};

Requirements
1. Use C++14.
2. Use STL containers and algorithms.
3. Remove duplicate elements using `sort()`, `unique()` and `erase()`.
4. Print the final vector.
5. Explain the time complexity of each operation.

Question 1. Remove duplicate elements from a vector using STL.
Given: 
std::vector<int> v = {10, 20, 10, 30, 20, 40, 50, 30};
Output:
10 20 30 40 50

Requirements:
1. Use C++14.
2. Use STL containers and algorithms.
3. Explain how sort(), unique() and erase() work.
4. Explain the time complexity.

*/

//Remove duplicate elements from a vector using STL.
#include <iostream>
#include <vector>
#include <algorithm>
int main(){
    std::vector<int> v = {10, 20, 10, 30, 20, 40, 50, 30};

    // Sort the vector
    std::sort(v.begin(), v.end());  
    
    // Remove consecutive duplicates using unique()
    auto last = std::unique(v.begin(), v.end());
    
    // Erase the unwanted elements
    v.erase(last, v.end());
    
    // Print the final vector
    for (const auto& elem : v) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
    return 0;
}
/*
Expected Output
10 20 30 40 50

Interview Discussion
- Why do we call `sort()` before `unique()`?
- What does `unique()` actually return?
- Does `unique()` physically remove elements?
- What is the erase-remove idiom?
- What is the overall time complexity?
*/