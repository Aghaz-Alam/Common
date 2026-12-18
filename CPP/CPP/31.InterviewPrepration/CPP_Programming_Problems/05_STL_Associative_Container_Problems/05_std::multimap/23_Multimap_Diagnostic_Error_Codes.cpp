/*
Problem 23: Diagnostic Error Code Mapping
File: 23_Multimap_Diagnostic_Error_Codes.cpp

Concepts: std::multimap, Duplicate Keys, Error Classification, equal_range().

Problem Statement
Create a diagnostic error management system where multiple error descriptions can belong to the same error code.

Requirements
1. Store diagnostic error codes as keys.
2. Store error descriptions as values.
3. Allow duplicate error codes.
4. Search for all descriptions associated with an error code.
5. Display all diagnostic records in sorted key order.
6. Count how many descriptions are associated with each error code.
*/

#include <iostream>
#include <map>
#include <string>
#include <utility>

int main()
{
    // Step 1: Create a multimap
    // Key   -> Diagnostic error code
    // Value -> Error description

    std::multimap<int, std::string> diagnosticErrors;

    // Step 2: Insert diagnostic error records

    diagnosticErrors.insert( std::make_pair(1001, "Engine Temperature High"));

    diagnosticErrors.insert( std::make_pair(1002, "Battery Voltage Low"));

    diagnosticErrors.insert( std::make_pair(1001, "Engine Coolant Temperature Warning"));

    diagnosticErrors.insert( std::make_pair(1003, "Brake System Fault"));

    diagnosticErrors.insert( std::make_pair(1002, "Battery Charging Failure"));

    diagnosticErrors.insert( std::make_pair(1001, "Engine Temperature Sensor Fault"));

    diagnosticErrors.insert( std::make_pair(1004, "Transmission Communication Error"));

    diagnosticErrors.insert( std::make_pair(1003, "ABS Sensor Failure"));

    // Step 3: Display all diagnostic records in sorted key order

    std::cout << "All Diagnostic Error Records:\n";

    for (auto it = diagnosticErrors.begin(); it != diagnosticErrors.end(); ++it)
    {
        std::cout << "Error Code: " << it->first << " | Description: " << it->second << '\n';
    }

    // Step 4: Search all descriptions associated with an error code

    int searchCode = 1001;

    std::cout << "\nSearching descriptions for Error Code: " << searchCode << '\n';

    auto searchIt = diagnosticErrors.find(searchCode);

    if (searchIt != diagnosticErrors.end())
    {
        auto range = diagnosticErrors.equal_range(searchCode);

        for (auto it = range.first; it != range.second; ++it)
        {
            std::cout << "- " << it->second << '\n';
        }
    }
    else
    {
        std::cout << "No descriptions found for this error code.\n";
    }

    // Step 5: Count descriptions associated with each error code

    std::cout << "\nNumber of Descriptions per Error Code:\n";

    for (auto it = diagnosticErrors.begin(); it != diagnosticErrors.end(); )
    {
        int errorCode = it->first;

        std::size_t totalDescriptions = diagnosticErrors.count(errorCode);

        std::cout << "Error Code: " << errorCode << " | Total Descriptions: " << totalDescriptions << '\n';

        // Move iterator to the next distinct error code
        it = diagnosticErrors.upper_bound(errorCode);
    }

    return 0;
}
/*
Expected Output
All Diagnostic Error Records:
Error Code: 1001 | Description: Engine Temperature High
Error Code: 1001 | Description: Engine Coolant Temperature Warning
Error Code: 1001 | Description: Engine Temperature Sensor Fault
Error Code: 1002 | Description: Battery Voltage Low
Error Code: 1002 | Description: Battery Charging Failure
Error Code: 1003 | Description: Brake System Fault
Error Code: 1003 | Description: ABS Sensor Failure
Error Code: 1004 | Description: Transmission Communication Error

Searching descriptions for Error Code: 1001
- Engine Temperature High
- Engine Coolant Temperature Warning
- Engine Temperature Sensor Fault

Number of Descriptions per Error Code:
Error Code: 1001 | Total Descriptions: 3
Error Code: 1002 | Total Descriptions: 2
Error Code: 1003 | Total Descriptions: 2
Error Code: 1004 | Total Descriptions: 1


Note: The keys are sorted in ascending order. 
Do not rely on insertion order for descriptions sharing the same key.

--------------------------------------

A. Declaring the multimap
std::multimap<int, std::string> diagnosticErrors;

Here:
- int represents the diagnostic error code.
- std::string represents the error description.

For example, the same error code can have multiple descriptions:
diagnosticErrors.insert(std::make_pair(1001, "Engine Temperature High"));

diagnosticErrors.insert(std::make_pair(1001, "Engine Coolant Temperature Warning"));

diagnosticErrors.insert(std::make_pair(1001, "Engine Temperature Sensor Fault"));

All three records are accepted because multimap allows duplicate keys.

-----------------------------
B. insert() — Adding diagnostic records
diagnosticErrors.insert(std::make_pair(1001, "Engine Temperature High"));

std::make_pair() creates a pair containing the key and value.
The insert() function adds that pair to the multimap.
Unlike map, multimap does not reject an insertion just because the key already exists.

----------------------------
C. find() — Checking whether an error code exists
auto searchIt = diagnosticErrors.find(1001);

if (searchIt != diagnosticErrors.end())
{
    std::cout << searchIt->second;
}

- If the error code exists, find() returns an iterator to a matching record.
- If it does not exist, it returns end().
Important: find() returns only one matching record. 
To retrieve all descriptions, use equal_range().

----------------------------------
D. equal_range() — Finding all descriptions
auto range = diagnosticErrors.equal_range(1001);

for (auto it = range.first; it != range.second; ++it)
{
    std::cout << it->second << '\n';
}

equal_range() returns a pair of iterators.
Iterator	                                    Meaning
range.first	First record matching error code    1001
range.second	                                Position immediately after the last matching record

The loop displays every description associated with error code 1001.

---------------------------------
E. count() — Counting descriptions
std::size_t total = diagnosticErrors.count(1001);

If error code 1001 has three descriptions, count() returns 3.

This is useful when we need to know how many descriptions are associated with a particular 
diagnostic error code.

--------------------------------
F. upper_bound() — Moving to the next distinct error code
Consider this code:
for (auto it = diagnosticErrors.begin(); it != diagnosticErrors.end(); )
{
    int errorCode = it->first;
    std::size_t total = diagnosticErrors.count(errorCode);
    std::cout << errorCode << " : " << total << '\n';
    it = diagnosticErrors.upper_bound(errorCode);
}

Why do we use upper_bound() here?
Suppose the multimap contains:
1001 -> Engine Temperature High
1001 -> Coolant Temperature Warning
1001 -> Temperature Sensor Fault
1002 -> Battery Voltage Low
1002 -> Battery Charging Failure
1003 -> Brake System Fault

When the iterator is at error code 1001, count() returns 3.

After displaying the count:
it = diagnosticErrors.upper_bound(1001);

The iterator moves to the first element whose key is greater than 1001, which is 1002.
This skips the remaining records for 1001 and prevents displaying the same error code multiple times.
*/