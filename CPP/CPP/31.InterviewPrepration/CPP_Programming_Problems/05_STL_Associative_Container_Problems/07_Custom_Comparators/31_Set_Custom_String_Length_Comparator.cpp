/*
Problem 31: Sort Strings by Length
File: 31_Set_Custom_String_Length_Comparator.cpp

Concepts: Custom Comparator, String Comparison, std::set, Strict Weak Ordering.

Problem Statement
Create a set of strings that sorts words according to their length.

Requirements
1. Create a set using a custom comparator.
2. Sort strings by length in ascending order.
3. If two strings have the same length, sort them alphabetically.
4. Insert multiple strings.
5. Display the strings in the required order.
6. Demonstrate why the comparator must define a strict weak ordering.
*/

#include <iostream>
#include <set>
#include <string>

// Step 1: Create a custom comparator

struct StringLengthComparator
{
    bool operator()(const std::string& a,
                    const std::string& b) const
    {
        // First condition: Sort by length in ascending order
        if (a.length() != b.length())
        {
            return a.length() < b.length();
        }

        // Second condition: If lengths are equal,
        // sort strings alphabetically
        return a < b;
    }
};

int main()
{
    // Step 2: Create a set using custom comparator

    std::set<std::string, StringLengthComparator> words;

    // Step 3: Insert multiple strings

    words.insert("pear");
    words.insert("fig");
    words.insert("apple");
    words.insert("kiwi");
    words.insert("banana");
    words.insert("grape");
    words.insert("plum");
    words.insert("date");
    words.insert("fig");

    // Step 4: Display strings in required order

    std::cout << "Strings Sorted by Length:\n";

    for (auto it = words.begin(); it != words.end(); ++it)
    {
        std::cout << *it
                  << " (Length: " << it->length() << ")\n";
    }

    // Step 5: Display total number of unique strings

    std::cout << "\nTotal Unique Strings: "
              << words.size() << '\n';

    return 0;
}
/*
Expected Output
Strings Sorted by Length:
fig (Length: 3)
date (Length: 4)
kiwi (Length: 4)
pear (Length: 4)
plum (Length: 4)
apple (Length: 5)
grape (Length: 5)
banana (Length: 6)
Total Unique Strings: 8

Notice:
- fig comes first because it has only 3 characters.
- date, kiwi, pear, and plum all have 4 characters, so they are sorted alphabetically.
- apple and grape both have 5 characters, so they are also sorted alphabetically.
- The duplicate "fig" is stored only once because we are using std::set.

-----------------------------------
Understanding the Custom Comparator
This is the most important part of the problem.
struct StringLengthComparator
{
    bool operator()(const std::string& a, const std::string& b) const
    {
        if (a.length() != b.length())
        {
            return a.length() < b.length();
        }

        return a < b;
    }
};

We have implemented two comparison conditions.

-----------------------------------
A. First condition: Sort by string length

if (a.length() != b.length())
{
    return a.length() < b.length();
}

This compares the lengths of two strings.

For example:
a = "fig";       // Length = 3
b = "apple";     // Length = 5

The comparison becomes:
3 < 5

Result: true.

Therefore, "fig" comes before "apple".

-----------------------------------
B. Second condition: Sort alphabetically
return a < b;

What happens when both strings have the same length?

For example:
a = "pear";      // Length = 4
b = "date";      // Length = 4

Since both have the same length, the first condition is skipped.

The comparator executes:
return a < b;

This performs lexicographical comparison (dictionary-style ordering).
"pear" < "date"

Result: false.

Therefore, "date" comes before "pear".

-----------------------------------
C. Understanding both conditions together
String A	    String B	    Comparison	    Result
"""fig"""	    """apple"""	    Length: 3 vs 5	fig first
"""date"""	    """pear"""	    Alphabetical	date first
"""apple"""	    """grape"""	    Alphabetical	apple first
"""banana"""	"""fig"""	    Length: 6 vs 3	fig first

The comparator first considers length. 
Alphabetical ordering is used only when lengths are equal.

-----------------------------------
4. Understanding Strict Weak Ordering
This is an important C++ STL interview concept.

Strict weak ordering means that a comparator must follow specific logical rules so that 
containers such as set, map, multiset, and multimap can maintain a consistent ordering.

There are four important properties.
A. Irreflexivity
An element must not come before itself.
For any string a:
compare(a, a) == false

Example:
"apple" < "apple"

Result: false.

Our comparator satisfies this condition.


B. Asymmetry
If a comes before b, then b must not come before a.

For example:
compare("fig", "apple") == true;

Then:
compare("apple", "fig") == false;

Both cannot be true simultaneously.


C. Transitivity
If a comes before b, and b comes before c, then a must also come before c.

For example:
fig < date
date < apple
fig < apple

Here, < represents our custom comparator's ordering, not ordinary alphabetical comparison.


D. Transitivity of equivalence
Two elements are equivalent when neither comes before the other.

If a is equivalent to b, and b is equivalent to c, then a must also be equivalent to c.

This ensures that the comparator creates consistent equivalence groups.

-----------------------------------
5. What Happens If We Write the Wrong Comparator?
Consider this comparator:
struct WrongComparator{
    bool operator()(const std::string& a, const std::string& b) const
    {
        return a.length() < b.length();
    }
};

This comparator considers only string length.
It does not compare the actual string contents when lengths are equal.

For example:
std::set<std::string, WrongComparator> words;

words.insert("pear");
words.insert("date");
words.insert("kiwi");

All three strings have four characters.

Under this comparator, none comes before another. 
Therefore, std::set considers them equivalent and retains only one of them.

-----------------------------------
Important distinction
This length-only comparator actually satisfies strict weak ordering. 
However, it does not satisfy our requirement to retain different words of equal length.

Now consider another incorrect comparator:
struct InvalidComparator
{
    bool operator()(const std::string& a, const std::string& b) const
    {
        return a.length() <= b.length();
    }
};

Why is this incorrect?

Consider:
return a.length() <= b.length();

When comparing a string with itself:
"apple".length() <= "apple".length()

This becomes:
5 <= 5

Result: true.

But a valid strict comparator must return false when comparing an element with itself.
Therefore, this comparator violates irreflexivity and does not provide strict weak ordering.
Do not use an invalid comparator with std::set; its behavior is not guaranteed.

-----------------------------------
6. Requirement Verification
Requirement	                                Implementation
1. Create set using custom comparator	    std::set<std::string, StringLengthComparator>
2. Sort by length ascending	                a.length() < b.length()
3. Equal lengths sorted alphabetically	    a < b
4. Insert multiple strings	                words.insert()
5. Display required order	                Iterate through the set
6. Demonstrate strict weak ordering	        Explain comparator properties and incorrect examples

All 6 requirements satisfied

-----------------------------------
7. Time Complexity
Let:
- n = number of strings.
- L = maximum string length.
Operation	            Time complexity
Insert one string	    O(L log n)
Insert n strings	    O(n L log n)
Display all strings	    O(n) iterations, plus output cost
Compare two strings	    O(L) worst case

The comparator may need to inspect string contents when their lengths are equal.

-----------------------------------
8. Interview Questions and Answers
1. What is a custom comparator?
A custom comparator defines how elements should be compared and ordered inside an STL container.

2. What is strict weak ordering?
It is a set of logical rules that a comparator must follow to maintain a consistent ordering.

3. Why do we need a second comparison condition?
Because multiple strings can have the same length. 
We use alphabetical comparison to determine their relative order and retain distinct strings.

4. What happens if we compare only string lengths?
Strings with identical lengths become equivalent according to the comparator. 
A set will retain only one string from each such equivalence group.

5. Is a.length() <= b.length() a valid comparator?
No. It violates irreflexivity because comparing an element with itself returns true.

6. Does std::set use == to identify duplicates?
No. It uses its comparator. Two elements are considered equivalent when:
!compare(a, b) && !compare(b, a)


7. Can we use a lambda instead of a function object?
Yes. A lambda can implement the same comparison logic, although this problem specifically 
asks for a custom comparator.

Important learning point: Problem 29 introduced multiple sorting conditions for employee objects. 
Problem 30 applied a comparator to map keys. Problem 31 applies the same idea to strings 
and introduces an important rule: a comparator must provide strict weak ordering, 
and its equivalence rules determine which elements a std::set considers duplicates.
*/