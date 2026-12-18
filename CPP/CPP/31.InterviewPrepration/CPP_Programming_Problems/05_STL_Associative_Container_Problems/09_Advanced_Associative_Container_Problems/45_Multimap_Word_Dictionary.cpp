/*
Problem 45: Word Dictionary with Multiple Meanings
File: 45_Multimap_Word_Dictionary.cpp

Concepts: multimap, Duplicate Keys, equal_range(), String Processing.

Problem Statement
Create a dictionary system where one word can have multiple meanings.

Requirements
1. Use multimap to store words and their meanings.
2. Allow multiple meanings for the same word.
3. Search for a word.
4. Display all meanings associated with the word.
5. Count the number of meanings.
6. Remove a specific meaning without removing all meanings of the word.
7. Display all dictionary entries in alphabetical order.
*/

#include <iostream>
#include <map>
#include <string>

using namespace std;

int main()
{
    // Requirement 1: Create a multimap dictionary
    multimap<string, string> dictionary;

    // Requirement 2: Insert words with multiple meanings
    dictionary.insert({"Bright", "Giving out or reflecting light"});
    dictionary.insert({"Bright", "Intelligent or quick to learn"});
    dictionary.insert({"Bright", "Full of hope or promise"});

    dictionary.insert({"Run", "Move faster than walking"});
    dictionary.insert({"Run", "Manage or operate something"});
    dictionary.insert({"Run", "A continuous period of operation"});

    dictionary.insert({"Light", "Something that makes things visible"});
    dictionary.insert({"Light", "Not heavy"});
    dictionary.insert({"Light", "Pale in colour"});

    dictionary.insert({"Beautiful", "Pleasing to the senses"});
    dictionary.insert({"Beautiful", "Very attractive or lovely"});

    // Requirement 3: Search for a word
    string searchWord = "Bright";

    cout << "========== SEARCH WORD ==========\n";
    cout << "Searching for: " << searchWord << '\n';

    // Find all entries associated with the word
    auto meaningRange = dictionary.equal_range(searchWord);

    // Requirement 4: Display all meanings
    if (meaningRange.first == meaningRange.second)
    {
        cout << "Word not found in dictionary.\n";
    }
    else
    {
        cout << "\nMeanings of " << searchWord << ":\n";

        int count = 1;

        for (auto it = meaningRange.first;
             it != meaningRange.second; ++it)
        {
            cout << count << ". " << it->second << '\n';
            count++;
        }
    }

    // Requirement 5: Count the number of meanings
    int meaningCount = dictionary.count(searchWord);

    cout << "\nTotal meanings of " << searchWord
         << ": " << meaningCount << '\n';

    // Requirement 6: Remove one specific meaning
    string meaningToRemove = "Intelligent or quick to learn";

    cout << "\n========== REMOVE SPECIFIC MEANING ==========\n";
    cout << "Word: " << searchWord << '\n';
    cout << "Meaning to remove: " << meaningToRemove << '\n';

    meaningRange = dictionary.equal_range(searchWord);

    bool removed = false;

    for (auto it = meaningRange.first;
         it != meaningRange.second; ++it)
    {
        if (it->second == meaningToRemove)
        {
            dictionary.erase(it);
            removed = true;
            break;
        }
    }

    if (removed)
    {
        cout << "Meaning removed successfully.\n";
    }
    else
    {
        cout << "Meaning not found.\n";
    }

    // Display remaining meanings
    cout << "\nRemaining meanings of " << searchWord << ":\n";

    meaningRange = dictionary.equal_range(searchWord);

    if (meaningRange.first == meaningRange.second)
    {
        cout << "No meanings available.\n";
    }
    else
    {
        int count = 1;

        for (auto it = meaningRange.first;
             it != meaningRange.second; ++it)
        {
            cout << count << ". " << it->second << '\n';
            count++;
        }
    }

    cout << "\nUpdated meaning count: "
         << dictionary.count(searchWord) << '\n';

    // Requirement 7: Display all entries alphabetically
    cout << "\n========== COMPLETE DICTIONARY ==========\n";

    for (const auto& entry : dictionary)
    {
        cout << "Word: " << entry.first
             << " | Meaning: " << entry.second << '\n';
    }

    cout << "\nTotal dictionary entries: "
         << dictionary.size() << '\n';

    return 0;
}
/*
Expected output

========== SEARCH WORD ==========
Searching for: Bright

Meanings of Bright:
1. Giving out or reflecting light
2. Intelligent or quick to learn
3. Full of hope or promise

Total meanings of Bright: 3

========== REMOVE SPECIFIC MEANING ==========
Word: Bright
Meaning to remove: Intelligent or quick to learn
Meaning removed successfully.

Remaining meanings of Bright:
1. Giving out or reflecting light
2. Full of hope or promise

Updated meaning count: 2

========== COMPLETE DICTIONARY ==========
Word: Beautiful | Meaning: Pleasing to the senses
Word: Beautiful | Meaning: Very attractive or lovely
Word: Bright | Meaning: Giving out or reflecting light
Word: Bright | Meaning: Full of hope or promise
Word: Light | Meaning: Something that makes things visible
Word: Light | Meaning: Not heavy
Word: Light | Meaning: Pale in colour
Word: Run | Meaning: Move faster than walking
Word: Run | Meaning: Manage or operate something
Word: Run | Meaning: A continuous period of operation

Total dictionary entries: 10


-------------------------------------
Detailed explanation
A. Why do we use multimap?
Declaration:
multimap<string, string> dictionary;
A multimap stores key-value pairs and allows multiple entries with equivalent keys.

In our dictionary:
Key   = Word
Value = Meaning

For example:
dictionary.insert({"Bright", "Giving out or reflecting light"});
dictionary.insert({"Bright", "Intelligent or quick to learn"});
dictionary.insert({"Bright", "Full of hope or promise"});
All three entries are stored, even though the key is the same.

The dictionary conceptually contains:
Dictionary entries:
Bright:
Giving out or reflecting light
Intelligent or quick to learn
Full of hope or promise

Run:
Move faster than walking
Manage or operate something
A continuous period of operation

Light:
Something that makes things visible
Not heavy
Pale in colour


B. Inserting multiple meanings
dictionary.insert({
    "Bright",
    "Giving out or reflecting light"
});
Here, insert() adds one key-value pair.

We can insert another entry with the same key:
dictionary.insert({
    "Bright",
    "Intelligent or quick to learn"
});
Unlike map, multimap accepts both entries.

Important difference:
map	multimap
Unique keys	Duplicate keys allowed
One mapped value per key	Multiple mapped values per key
operator[] available	operator[] unavailable
find() finds one matching entry	equal_range() retrieves the matching range


---------------------------------
C. Searching using equal_range()
This is the most important operation in this problem.
auto meaningRange = dictionary.equal_range(searchWord);

Suppose:
string searchWord = "Bright";

The equal_range() function returns a pair of iterators:
pair<iterator, iterator>
- first: Iterator to the first matching entry.
- second: Iterator to the position immediately after the last matching entry.

Conceptually:
Searching for "Bright":
first:
Bright → Giving out or reflecting light
Bright → Intelligent or quick to learn
Bright → Full of hope or promise

second:
First entry after the Bright group
The matching range includes first but excludes second.

To display all meanings:
for (auto it = meaningRange.first;it != meaningRange.second; ++it)
{
    cout << it->second << '\n';
}

Remember:
it->first

Returns the word.
it->second

Returns the meaning.
We print it->second because we only want to display the meanings.

------------------------------------
D. Counting the number of meanings using count()
int meaningCount = dictionary.count(searchWord);

For example:
dictionary.count("Bright");

Returns:
3

Why?
Because three entries have the key "Bright".
After removing one meaning, the count becomes 2.
Important: In a multimap, count(key) counts all entries with an equivalent key, 
not just unique keys.

-----------------------------
E. Removing only one specific meaning
This is another important part of the problem.
We want to remove:
Intelligent or quick to learn

But we must preserve the other meanings of "Bright".
First, retrieve the matching range:
auto meaningRange = dictionary.equal_range(searchWord);

Then iterate through only the entries belonging to that word:
for (auto it = meaningRange.first;it != meaningRange.second; ++it)
{
    if (it->second == meaningToRemove)
    {
        dictionary.erase(it);
        break;
    }
}
Let us understand this step by step.
Step 1: Compare the meaning
if (it->second == meaningToRemove)
Checks whether the current meaning matches the meaning we want to delete.

Step 2: Erase using the iterator
dictionary.erase(it);
Removes only the element pointed to by that iterator.

Step 3: Stop searching
break;
We stop because we have found and removed the required meaning.

Why not use this?
dictionary.erase("Bright");
Because erase(key) removes all entries associated with that key.
For our requirement, that would delete all three meanings.

-----------------------------
F. Difference between erase(key) and erase(iterator)
Operation	                        What it removes
"dictionary.erase(""Bright"")"	    All meanings associated with Bright
dictionary.erase(it)	            Only the entry pointed to by it
dictionary.erase(first, last)	    All entries in the iterator range
This distinction is especially important when working with multimap and multiset.

-------------------------------
G. Displaying all dictionary entries alphabetically
for (const auto& entry : dictionary)
{
    cout << entry.first << " : "<< entry.second << '\n';
}
A multimap automatically maintains sorted order according to its key comparator.
In our case, the keys are strings, so the words are displayed in alphabetical 
(lexicographical) order.

For example:
Beautiful
Bright
Light
Run

Note: The ordering of different meanings belonging to equivalent keys should not 
be used as a separate alphabetical sorting guarantee. 

This program displays the meanings in their stored equivalent-key order.


--------------------------------
5. Important multimap functions
Function	            Purpose	                            Return value
insert()	            Inserts a key-value pair	        Iterator
find(key)	            Finds one matching entry	        Iterator
equal_range(key)	    Retrieves all matching entries	    Pair of iterators
count(key)	            Counts entries with the key	        Number of entries
erase(key)	            Removes all entries for the key	    Number removed
erase(iterator)	        Removes one entry	                Iterator to next entry
size()	                Returns total entries	            Number of entries
empty()	                Checks whether container is empty	Boolean

Time and space complexity
Let:
- n = Total dictionary entries.
- k = Number of meanings associated with the searched word.

Operation	                            Time complexity
Insert one meaning	                    O(log n)
Search using equal_range()	            O(log n + k) including traversal
Count meanings	                        O(log n + k)
Remove one meaning after finding it	    O(log n + k) including search
Display all entries	                    O(n)
Get total dictionary size	            O(1)
Overall space complexity:               O(n), because we store all dictionary entries.

------------------------------------
Q1. Why do we use multimap instead of map?
Because one word can have multiple meanings. multimap supports duplicate keys.


Q2. Can we use operator[] with multimap?
No. multimap does not support operator[] because multiple mapped values can exist 
for the same key.


Q3. How do you retrieve all meanings of a word?
Use equal_range() and iterate from the returned first iterator until the 
second iterator.


Q4. What is the difference between find() and equal_range()?
find() returns one matching entry, whereas equal_range() returns the complete 
range of entries with equivalent keys.


Q5. How do you remove only one meaning?
Find the required entry and call erase(iterator).


Q6. What happens when we call erase(key) on a multimap?
All entries with an equivalent key are removed.


Q7. Does multimap maintain alphabetical order?
Yes, when the key is a string and the default comparator is used, 
keys are maintained in lexicographical order.


Q8. Does count() return the number of unique words?
No. It returns the number of entries associated with the specified key.


Q9. Can two entries have the same word and same meaning?
Yes. A multimap allows equivalent keys and does not automatically remove 
duplicate key-value pairs.


Q10. What is the difference between multimap and multiset?
- multimap stores key-value pairs.
- multiset stores individual elements.
- Both allow duplicate keys or elements, respectively.

Key interview takeaway: multimap is useful whenever one key can have multiple 
associated values. 
Remember the difference between erase(key), which removes all matching entries, 
and erase(iterator), which removes only one specific entry.

*/