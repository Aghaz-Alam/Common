/*
Problem 42: Log Analysis and Error Grouping
File: 42_Log_Analysis_Associative_Containers.cpp

Concepts: unordered_map, multimap, set, Frequency Counting, Grouping.

Problem Statement
Create a log analysis system that groups and analyzes error messages.

Requirements
1. Create log records containing timestamp, error code, and message.
2. Use unordered_map to count occurrences of each error code.
3. Use multimap to group error messages by error code.
4. Use set to store unique error codes.
5. Find the most frequently occurring error code.
6. Display all messages associated with a selected error code.
7. Display unique error codes in sorted order.
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <map>
#include <set>
#include <string>
#include <iomanip>

using namespace std;

// Structure to store one log record
struct LogRecord
{
    string timestamp;
    int errorCode;
    string message;

    LogRecord(string time, int code, string msg)
        : timestamp(time), errorCode(code), message(msg)
    {
    }
};

int main()
{
    // Store all log records
    vector<LogRecord> logs;

    // Requirement 2: Count occurrences of each error code
    unordered_map<int, int> errorFrequency;

    // Requirement 3: Group messages by error code
    multimap<int, string> errorMessages;

    // Requirement 4: Store unique error codes
    set<int> uniqueErrorCodes;

    // Create log records
    logs.push_back(LogRecord("10:00:01", 1001,
                             "Sensor communication failure"));

    logs.push_back(LogRecord("10:00:05", 1002,
                             "Network connection timeout"));

    logs.push_back(LogRecord("10:00:10", 1001,
                             "Sensor reading unavailable"));

    logs.push_back(LogRecord("10:00:15", 1003,
                             "Memory allocation failure"));

    logs.push_back(LogRecord("10:00:20", 1002,
                             "Network response timeout"));

    logs.push_back(LogRecord("10:00:25", 1001,
                             "Sensor communication restored"));

    logs.push_back(LogRecord("10:00:30", 1004,
                             "Invalid diagnostic response"));

    logs.push_back(LogRecord("10:00:35", 1002,
                             "Network connection lost"));

    // Process log records
    for (int i = 0; i < logs.size(); i++)
    {
        // Count error code occurrences
        errorFrequency[logs[i].errorCode]++;

        // Group messages using error code
        errorMessages.insert(
            {logs[i].errorCode, logs[i].message}
        );

        // Store unique error codes
        uniqueErrorCodes.insert(logs[i].errorCode);
    }

    // Display all log records
    cout << "========== LOG RECORDS ==========\n";

    for (int i = 0; i < logs.size(); i++)
    {
        cout << "Timestamp : " << logs[i].timestamp << '\n';
        cout << "Error Code: " << logs[i].errorCode << '\n';
        cout << "Message   : " << logs[i].message << '\n';
        cout << "-------------------------------\n";
    }

    // Display error frequency
    cout << "\n========== ERROR FREQUENCY ==========\n";

    for (const auto& entry : errorFrequency)
    {
        cout << "Error Code: " << entry.first
             << " | Occurrences: " << entry.second << '\n';
    }

    // Requirement 5: Find the most frequently occurring error code
    int maximumFrequency = 0;

    for (const auto& entry : errorFrequency)
    {
        if (entry.second > maximumFrequency)
        {
            maximumFrequency = entry.second;
        }
    }

    cout << "\n========== MOST FREQUENT ERROR CODE ==========\n";

    for (const auto& entry : errorFrequency)
    {
        if (entry.second == maximumFrequency)
        {
            cout << "Error Code: " << entry.first
                 << " | Occurrences: " << entry.second << '\n';
        }
    }

    // Requirement 6: Display messages for a selected error code
    int selectedErrorCode = 1001;

    cout << "\n========== MESSAGES FOR ERROR CODE "
         << selectedErrorCode << " ==========\n";

    auto messageRange = errorMessages.equal_range(selectedErrorCode);

    if (messageRange.first == messageRange.second)
    {
        cout << "No messages found for this error code.\n";
    }
    else
    {
        for (auto it = messageRange.first;
             it != messageRange.second; ++it)
        {
            cout << it->second << '\n';
        }
    }

    // Requirement 7: Display unique error codes in sorted order
    cout << "\n========== UNIQUE ERROR CODES ==========\n";

    for (const auto& code : uniqueErrorCodes)
    {
        cout << code << '\n';
    }

    cout << "\nTotal Log Records : " << logs.size() << '\n';
    cout << "Unique Error Codes: " << uniqueErrorCodes.size() << '\n';

    return 0;
}
/*
Expected output

========== LOG RECORDS ==========
Timestamp : 10:00:01
Error Code: 1001
Message   : Sensor communication failure
-------------------------------
Timestamp : 10:00:05
Error Code: 1002
Message   : Network connection timeout
-------------------------------
Timestamp : 10:00:10
Error Code: 1001
Message   : Sensor reading unavailable
-------------------------------
Timestamp : 10:00:15
Error Code: 1003
Message   : Memory allocation failure
-------------------------------
Timestamp : 10:00:20
Error Code: 1002
Message   : Network response timeout
-------------------------------
Timestamp : 10:00:25
Error Code: 1001
Message   : Sensor communication restored
-------------------------------
Timestamp : 10:00:30
Error Code: 1004
Message   : Invalid diagnostic response
-------------------------------
Timestamp : 10:00:35
Error Code: 1002
Message   : Network connection lost
-------------------------------

========== ERROR FREQUENCY ==========
Error Code: 1004 | Occurrences: 1
Error Code: 1003 | Occurrences: 1
Error Code: 1002 | Occurrences: 3
Error Code: 1001 | Occurrences: 3

========== MOST FREQUENT ERROR CODE ==========
Error Code: 1002 | Occurrences: 3
Error Code: 1001 | Occurrences: 3

========== MESSAGES FOR ERROR CODE 1001 ==========
Sensor communication failure
Sensor reading unavailable
Sensor communication restored

========== UNIQUE ERROR CODES ==========
1001
1002
1003
1004

Total Log Records : 8
Unique Error Codes: 4

Important: The unordered_map frequency display order is not guaranteed. 
The example output above is one possible order. 
The most-frequent section correctly displays both error codes because they are tied.


-----------------------------------
A. struct LogRecord
struct LogRecord{
    string timestamp;
    int errorCode;
    string message;
};

A structure groups related variables into one record.

Instead of maintaining three separate collections for timestamps, error codes, and messages, 
we keep all three together.

For example:
LogRecord log1(
    "10:00:01",
    1001,
    "Sensor communication failure"
);

This creates one complete log record.
Constructor and initialization list:
LogRecord(string time, int code, string msg) : timestamp(time), errorCode(code), message(msg)
{
}

The constructor initializes the structure members when an object is created.
- time initializes timestamp.
- code initializes errorCode.
- msg initializes message.

--------------------------------
B. vector<LogRecord>
vector<LogRecord> logs;

Why use a vector?
We need to store multiple log records. Each record contains a timestamp, error code, and message.

Adding records:
logs.push_back(LogRecord(
    "10:00:01",
    1001,
    "Sensor communication failure"
));

Here:
- LogRecord(...) creates a record.
- push_back() adds that record to the vector.
The vector preserves the order in which records were added.

--------------------------------
C. unordered_map<int, int> — Frequency counting
unordered_map<int, int> errorFrequency;

This container stores:
- Key: Error code.
- Value: Number of occurrences.

For example:
Frequency data
Key (error code)	Value (count)
1001	            3
1002	            3
1003	            1
1004	            1

The important statement is:
errorFrequency[logs[i].errorCode]++;

Let's understand it step by step.
Suppose the current error code is 1001.

First occurrence:
errorFrequency[1001]++;

If key 1001 does not exist, operator[] inserts it with a default integer value of 0.
Then ++ increments it to 1.

Second occurrence:
errorFrequency[1001]++;

The key already exists, so its value becomes 2.

Third occurrence:
Its value becomes 3.
Therefore, this single statement performs frequency counting.
--------------------------------------

D. multimap<int, string> — Grouping messages
multimap<int, string> errorMessages;

This container stores:
- Key: Error code.
- Value: Error message.

Why multimap instead of map?
Because the same error code can have multiple messages.

For example:
Error code	Message
1001	    Sensor communication failure
1001	    Sensor reading unavailable
1001	    Sensor communication restored
1002	    Network connection timeout
1002	    Network response timeout
1002	    Network connection lost

A normal map does not allow duplicate keys. 
A multimap allows multiple entries with equivalent keys.

Insert a message:
errorMessages.insert(
    {1001, "Sensor communication failure"}
);

Another message with the same key:
errorMessages.insert(
    {1001, "Sensor reading unavailable"}
);

Both entries are stored.

--------------------------------------
E. set<int> — Unique error codes
set<int> uniqueErrorCodes;

A set provides two important properties:
1. It stores unique elements.
2. It automatically maintains sorted order.
Insertion:
uniqueErrorCodes.insert(1001);
uniqueErrorCodes.insert(1002);
uniqueErrorCodes.insert(1001);

The third insertion does not create another 1001.

The result is:
1001
1002

Even though 1001 was inserted twice, it appears only once.

--------------------------------------
F. Finding the most frequent error code
First, find the maximum frequency:
int maximumFrequency = 0;

for (const auto& entry : errorFrequency)
{
    if (entry.second > maximumFrequency)
    {
        maximumFrequency = entry.second;
    }
}

Remember:
- entry.first represents the error code.
- entry.second represents its frequency.

For our data:
Error code	Frequency
1001	    3
1002	    3
1003	    1
1004	    1

The maximum frequency is 3.

Now we use another loop:
for (const auto& entry : errorFrequency)
{
    if (entry.second == maximumFrequency)
    {
        cout << entry.first;
    }
}

Why do we need a second loop?
Because two or more error codes can have the same maximum frequency.
If we print only when a new maximum is found, we may miss another error code with the same frequency. 
The second loop displays every tied result.
--------------------------------------

G. equal_range() — Retrieve all messages for an error code
This is one of the most important multimap operations in this problem.
auto messageRange = errorMessages.equal_range(1001);

equal_range(key) returns a pair of iterators:
- first: Points to the first matching entry.
- second: Points just after the last matching entry.

Conceptually:
Multimap entries for error code 1001
first → 1001 | Sensor communication failure

1001 | Sensor reading unavailable
1001 | Sensor communication restored
second → First entry after the matching group

We iterate from first until second, excluding second.
Code:
for (auto it = messageRange.first;it != messageRange.second; ++it)
{
    cout << it->second << '\n';
}

Here:
- it->first is the error code.
- it->second is the message.
- ++it moves to the next entry.
- The loop stops when it reaches messageRange.second.
This retrieves all messages for the selected error code without scanning the entire multimap.

5. Why do we need three different containers?
Requirement	Container	Reason
Count error occurrences	unordered_map	Fast average lookup and frequency updates
Group messages by error code	multimap	Multiple messages can share one key
Store unique error codes	set	Removes duplicates and maintains sorted order

The important lesson is that different containers solve different problems. 
We are not using three containers to store the same information unnecessarily; 
each supports a separate operation.

6. Time and space complexity
Let:
- n = Total number of log records.
- u = Number of unique error codes.
- k = Number of messages associated with the selected error code.

Operation	                                Time complexity
Insert into vector	                        Amortized O(1) per record
Frequency counting with unordered_map	    Average O(n) overall
Insert into multimap	                    O(n log n) overall
Insert into set	                            O(n log u) overall
Find maximum frequency	                    O(u)
Display all matching messages	            O(log n + k)
Display sorted unique codes	                O(u)

Overall time complexity: O(n log n), dominated by multimap insertion.

Space complexity: O(n + u), which simplifies to O(n), because the log records and 
grouped messages can each store up to n entries.
*/