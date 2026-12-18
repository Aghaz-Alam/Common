/*
Problem 38: Custom Hashing — Vehicle Registration
File: 38_Unordered_Map_Custom_Vehicle_Hash.cpp

Concepts: Custom Hashing, Custom Equality, unordered_map, Composite Keys.

Problem Statement
Create a vehicle registration system using a composite key.

Requirements
1. Create a VehicleKey structure containing manufacturer and registration number.
2. Use VehicleKey as the key in an unordered_map.
3. Implement a custom hash function using both fields.
4. Implement custom equality to compare both fields.
5. Store vehicle owner information as the mapped value.
6. Search using manufacturer and registration number.
7. Prevent duplicate vehicle keys.
*/

#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

// Structure representing a vehicle's unique key
struct VehicleKey{
    string manufacturer;
    string registrationNumber;

    VehicleKey(string make, string regNumber) : manufacturer(make), registrationNumber(regNumber)
    {
    }
};

// Custom hash function
struct VehicleHash
{
    size_t operator()(const VehicleKey& vehicle) const
    {
        size_t hash1 = hash<string>()(vehicle.manufacturer);
        size_t hash2 = hash<string>()(vehicle.registrationNumber);

        // Combine hashes of manufacturer and registration number
        return hash1 ^ (hash2 << 1);
    }
};

// Custom equality function
struct VehicleEqual
{
    bool operator()(const VehicleKey& v1,
                    const VehicleKey& v2) const
    {
        return v1.manufacturer == v2.manufacturer &&
               v1.registrationNumber == v2.registrationNumber;
    }
};

int main()
{
    // VehicleKey is the key and owner name is the mapped value
    unordered_map<VehicleKey, string, VehicleHash, VehicleEqual> vehicles;

    // Insert vehicle records
    vehicles.insert({
        VehicleKey("Tata", "KA01AB1234"), "Rahul"
    });

    vehicles.insert({
        VehicleKey("Hyundai", "KA02CD5678"), "Amit"
    });

    vehicles.insert({
        VehicleKey("Maruti", "KA03EF9012"), "Priya"
    });

    vehicles.insert({
        VehicleKey("Tata", "KA04GH3456"), "Sneha"
    });

    vehicles.insert({
        VehicleKey("Toyota", "KA05IJ7890"), "Kiran"
    });

    cout << "VEHICLE REGISTRATION\n";
    cout << "--------------------\n";

    // Display all registered vehicles
    for (const auto& entry : vehicles)
    {
        cout << "Manufacturer: " << entry.first.manufacturer
             << " | Registration: " << entry.first.registrationNumber
             << " | Owner: " << entry.second << endl;
    }

    // Search using manufacturer and registration number
    VehicleKey searchVehicle("Hyundai", "KA02CD5678");

    auto it = vehicles.find(searchVehicle);

    cout << "\nVEHICLE SEARCH\n";
    cout << "--------------\n";

    if (it != vehicles.end())
    {
        cout << "Vehicle found!\n";
        cout << "Manufacturer: " << it->first.manufacturer << endl;
        cout << "Registration: " << it->first.registrationNumber << endl;
        cout << "Owner: " << it->second << endl;
    }
    else
    {
        cout << "Vehicle not found.\n";
    }

    // Search for a vehicle that does not exist
    VehicleKey missingVehicle("Honda", "KA06KL1234");

    auto it2 = vehicles.find(missingVehicle);

    if (it2 == vehicles.end())
    {
        cout << "\nVehicle Honda KA06KL1234 not found.\n";
    }

    // Attempt to insert a duplicate vehicle key
    auto duplicateResult = vehicles.insert({
        VehicleKey("Tata", "KA01AB1234"), "Another Owner"
    });

    if (duplicateResult.second)
    {
        cout << "\nVehicle registered successfully.\n";
    }
    else
    {
        cout << "\nDuplicate vehicle key. Registration rejected.\n";
    }

    cout << "\nTotal registered vehicles: " << vehicles.size() << endl;

    return 0;
}
/*
Expected Output
The iteration order of unordered_map is unspecified. One possible output is:
VEHICLE REGISTRATION
--------------------
Manufacturer: Toyota | Registration: KA05IJ7890 | Owner: Kiran
Manufacturer: Tata | Registration: KA04GH3456 | Owner: Sneha
Manufacturer: Maruti | Registration: KA03EF9012 | Owner: Priya
Manufacturer: Hyundai | Registration: KA02CD5678 | Owner: Amit
Manufacturer: Tata | Registration: KA01AB1234 | Owner: Rahul

VEHICLE SEARCH
--------------
Vehicle found!
Manufacturer: Hyundai
Registration: KA02CD5678
Owner: Amit

Vehicle Honda KA06KL1234 not found.
Duplicate vehicle key. Registration rejected.
Total registered vehicles: 5

----------------------------------------
Understand the Concepts
A. What is a composite key?
A composite key is a key formed using two or more fields.

In this problem, we identify a vehicle using:
1. Manufacturer
2. Registration number

For example:
Manufacturer: Tata
Registration: KA01AB1234

Together, these two fields identify the vehicle record.

We cannot treat only the manufacturer as the unique key because a manufacturer can 
have many registered vehicles.

Similarly, the registration number is considered together with the manufacturer because 
that is the identity rule specified in this problem.

----------------------------------------
B. Understanding the VehicleKey structure
struct VehicleKey
{
    string manufacturer;
    string registrationNumber;

   VehicleKey(string make, string regNumber): manufacturer(make), registrationNumber(regNumber){}
};

This structure contains two data members.
Member	                Purpose	                    Example
manufacturer	        Vehicle manufacturer	    Tata
registrationNumber	    Vehicle registration	    KA01AB1234

Creating an object:
VehicleKey v1("Tata", "KA01AB1234");

The object contains both values.

----------------------------------------
C. Understanding the custom hash function
struct VehicleHash
{
    size_t operator()(const VehicleKey& vehicle) const
    {
        size_t hash1 = hash<string>()(vehicle.manufacturer);
        size_t hash2 = hash<string>()(vehicle.registrationNumber);

        return hash1 ^ (hash2 << 1);
    }
};

This function calculates a hash using both fields.

Step 1: Calculate the manufacturer's hash
size_t hash1 = hash<string>()(vehicle.manufacturer);

For "Tata", the standard string hash function calculates a hash value.



Step 2: Calculate the registration number's hash
size_t hash2 = hash<string>()(vehicle.registrationNumber);

For "KA01AB1234", another hash value is calculated.



Step 3: Combine both hash values
return hash1 ^ (hash2 << 1);

Here:
- << is the left-shift operator.
- ^ is the bitwise XOR operator.

The two hash values are combined to generate one hash value representing the composite key.
Composite hashing process:
                 -----------------------------------------
                 |               VehicleKey              |
                 |           Tata + KA01AB1234           |
                 |---------------------------------------| 
                 |                 |                     |
                 |  Manufacturer   |    Registration     |  
                 |   hash("Tata")  |   hash("KA01AB1234")|
                  ---------------------------------------
                                   |
                                   v
                            hash1 ^ (hash2 << 1) 


Combined hash value
Important: This is a simple hash-combination technique. 
Different vehicle keys can produce the same hash value. 
The equality function handles that correctly.


--------------------------------------
D. Understanding the custom equality function
struct VehicleEqual
{
    bool operator()(const VehicleKey& v1,
                    const VehicleKey& v2) const
    {
        return v1.manufacturer == v2.manufacturer &&
               v1.registrationNumber == v2.registrationNumber;
    }
};

This function compares both fields.

Consider:
VehicleKey v1("Tata", "KA01AB1234");
VehicleKey v2("Tata", "KA01AB1234");

Comparison:
v1.manufacturer == v2.manufacturer &&
v1.registrationNumber == v2.registrationNumber

Both comparisons return true.
Therefore, the two vehicle keys are equal.

Now consider:
VehicleKey v3("Tata", "KA02AB1234");

Even though the manufacturer is the same, the registration number is different.
Therefore, v1 and v3 are not equal.

--------------------------------------
E. Why must hashing and equality be consistent?
This is an important interview concept.
The following rule must always be satisfied:
If two vehicle keys are equal according to VehicleEqual, they must produce the same hash value.

For example:
VehicleKey v1("Tata", "KA01AB1234");
VehicleKey v2("Tata", "KA01AB1234");


Both fields match.

Therefore:
- Equality returns true.
- Both keys generate the same hash value.
Different keys can generate the same hash value. 
This is called a hash collision, and it is handled by checking equality.

--------------------------------------
F. Understanding the unordered_map declaration
unordered_map<VehicleKey, string, VehicleHash, VehicleEqual> vehicles;


There are four template parameters:
Parameter	                Meaning
VehicleKey	                Key type
string	                    Mapped value type (owner name)
VehicleHash	                Custom hash function
VehicleEqual	            Custom equality function

The relationship is:
Composite key	            Mapped value
Tata + KA01AB1234	        Rahul
Hyundai + KA02CD5678	    Amit
Maruti + KA03EF9012	        Priya
Tata + KA04GH3456	        Sneha
Toyota + KA05IJ7890	        Kiran

--------------------------------------
G. Understanding insertion
vehicles.insert({ VehicleKey("Tata", "KA01AB1234"), "Rahul" });

This inserts a key-value pair:
- Key: VehicleKey("Tata", "KA01AB1234")
- Value: "Rahul"
The container uses the custom hash and equality functions to manage the key.

--------------------------------------
H. Understanding search
VehicleKey searchVehicle("Hyundai", "KA02CD5678");
auto it = vehicles.find(searchVehicle);

We create a search key using both manufacturer and registration number.

The container:
1. Calculates the hash using both fields.
2. Selects the appropriate bucket.
3. Checks equality against candidate keys.
4. Returns an iterator if the key is found.

Access the result:
it->first.manufacturer
it->first.registrationNumber
it->second


Expression	                    Meaning
it->first	                    Complete VehicleKey
it->first.manufacturer	        Manufacturer
it->first.registrationNumber	Registration number
it->second	                    Vehicle owner

--------------------------------------
I. How duplicate vehicle keys are rejected
auto duplicateResult = vehicles.insert({VehicleKey("Tata", "KA01AB1234"), "Another Owner"});

This attempts to insert a vehicle with an existing manufacturer and registration number.
The equality function compares both fields and returns true.

Therefore, the second insertion is rejected.
if (duplicateResult.second)

- true: Insertion successful.
- false: Equivalent key already exists.
The original owner, Rahul, remains associated with the vehicle.

--------------------------------------
Important Test Cases
First vehicle key	    Second vehicle key	    Expected result
Tata, KA01AB1234	    Tata, KA01AB1234	    Equal
Tata, KA01AB1234	    Tata, KA02AB1234	    Not equal
Tata, KA01AB1234	    Hyundai, KA01AB1234	    Not equal
Maruti, KA03EF9012	    Maruti, KA03EF9012	    Equal

The string comparisons are case-sensitive. 
For example, "Tata" and "TATA" are considered different manufacturer names.

--------------------------------------
Time Complexity
Let n represent the number of registered vehicles.
Operation	            Average case	Worst case
Insert	                O(1)	        O(n)
Search (find)	        O(1)	        O(n)
Duplicate checking	    O(1)	        O(n)
Display all vehicles	O(n)	        O(n)

Hash calculation and string comparisons also take time proportional to the lengths of the strings.


--------------------------------------
Q1. What is a composite key?
A key formed using multiple fields to identify a record. 
Here, manufacturer and registration number together form the vehicle key.


Q2. Why do we need custom hashing?
Because VehicleKey is a user-defined structure, and 
C++14 does not provide a standard hash function for this structure.


Q3. Why do we hash both fields?
Both fields participate in identifying the vehicle, so the hash function combines both values.


Q4. What happens if the manufacturer is the same but registration numbers differ?
The equality function returns false. Both vehicle records can be stored.


Q5. What happens if both fields are identical?
The equality function returns true, and the second insertion is rejected.


Q6. Can two different vehicle keys have the same hash value?
Yes. This is a hash collision. 
The equality function distinguishes the keys.


Q7. Why use unordered_map instead of unordered_set?
Because we need to associate owner information with each vehicle key. 
unordered_map stores key-value pairs, whereas unordered_set stores only unique elements.


Q8. What happens if we change the manufacturer or registration number after insertion?
The key cannot be modified through an unordered_map iterator. 
To change the key, erase the existing entry and insert a new key-value pair.

Key takeaway: 
Problem 38 demonstrates a composite key in unordered_map. 
Both manufacturer and registration number participate in hashing and equality, 
while the mapped value stores the vehicle owner's information.
*/