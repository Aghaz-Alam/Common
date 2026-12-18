/*
Problem 41: Inventory Search and Duplicate Product Prices
File: 41_Inventory_Multi_Container.cpp

Concepts: std::map, std::multimap, std::set, Multiple Container Usage.

Problem Statement
Create an inventory management system using multiple associative containers.

Requirements
1. Use map to store unique product IDs and product names.
2. Use multimap to store product prices and product IDs.
3. Use set to store unique product categories.
4. Search for products by ID.
5. Retrieve all products having the same price.
6. Display unique product categories.
7. Demonstrate how each container serves a different requirement.
*/


#include <iostream>
#include <map>
#include <set>
#include <string>

using namespace std;

int main()
{
    // 1. Store unique product IDs and product names
    map<int, string> products;

    // 2. Store product prices and product IDs
    // Multiple products can have the same price
    multimap<double, int> productPrices;

    // 3. Store unique product categories
    set<string> categories;

    // Insert product records
    products.insert({101, "Laptop"});
    products.insert({102, "Mouse"});
    products.insert({103, "Keyboard"});
    products.insert({104, "Monitor"});
    products.insert({105, "Gaming Laptop"});
    products.insert({106, "Headphones"});

    // Insert price and product ID records
    productPrices.insert({55000, 101});
    productPrices.insert({800, 102});
    productPrices.insert({1500, 103});
    productPrices.insert({12000, 104});
    productPrices.insert({55000, 105});
    productPrices.insert({1500, 106});

    // Insert product categories
    categories.insert("Electronics");
    categories.insert("Accessories");
    categories.insert("Computer");
    categories.insert("Electronics");
    categories.insert("Accessories");
    categories.insert("Gaming");

    // Display all products
    cout << "PRODUCT INVENTORY\n";
    cout << "-----------------\n";

    for (const auto& entry : products)
    {
        cout << "Product ID: " << entry.first
             << " | Product Name: " << entry.second << endl;
    }

    // 4. Search for a product using product ID
    int searchId = 103;

    auto productIt = products.find(searchId);

    cout << "\nPRODUCT SEARCH\n";
    cout << "--------------\n";

    if (productIt != products.end())
    {
        cout << "Product found!\n";
        cout << "Product ID: " << productIt->first << endl;
        cout << "Product Name: " << productIt->second << endl;
    }
    else
    {
        cout << "Product ID " << searchId << " not found.\n";
    }

    // 5. Retrieve all products having the same price
    double searchPrice = 55000;

    auto priceRange = productPrices.equal_range(searchPrice);

    cout << "\nPRODUCTS WITH SAME PRICE\n";
    cout << "------------------------\n";

    if (priceRange.first == priceRange.second)
    {
        cout << "No products found at price "
             << searchPrice << endl;
    }
    else
    {
        for (auto it = priceRange.first; it != priceRange.second; ++it)
        {
            int productId = it->second;

            cout << "Price: " << it->first
                 << " | Product ID: " << productId
                 << " | Product Name: " << products.at(productId)
                 << endl;
        }
    }

    // 6. Display unique product categories
    cout << "\nUNIQUE PRODUCT CATEGORIES\n";
    cout << "-------------------------\n";

    for (const auto& category : categories)
    {
        cout << category << endl;
    }

    // Display container sizes
    cout << "\nCONTAINER INFORMATION\n";
    cout << "---------------------\n";

    cout << "Total products: " << products.size() << endl;
    cout << "Total price records: " << productPrices.size() << endl;
    cout << "Unique categories: " << categories.size() << endl;

    return 0;
}
/*
Expected Output
PRODUCT INVENTORY
-----------------
Product ID: 101 | Product Name: Laptop
Product ID: 102 | Product Name: Mouse
Product ID: 103 | Product Name: Keyboard
Product ID: 104 | Product Name: Monitor
Product ID: 105 | Product Name: Gaming Laptop
Product ID: 106 | Product Name: Headphones

PRODUCT SEARCH
--------------
Product found!
Product ID: 103
Product Name: Keyboard

PRODUCTS WITH SAME PRICE
------------------------
Price: 55000 | Product ID: 101 | Product Name: Laptop
Price: 55000 | Product ID: 105 | Product Name: Gaming Laptop

UNIQUE PRODUCT CATEGORIES
-------------------------
Accessories
Computer
Electronics
Gaming

CONTAINER INFORMATION
---------------------
Total products: 6
Total price records: 6
Unique categories: 4


------------------------------
Understand the Concepts
A. Why are we using three different containers?
Each container has a specific responsibility.
Container	Key	Value	Purpose
map	Product ID	Product name	Unique product IDs
multimap	Product price	Product ID	Multiple products can have the same price
set	Category name	No separate value	Unique categories

Let's understand each one.


------------------------------
B. Understanding std::map
Declaration:
map<int, string> products;

Here:
- int represents the product ID.
- string represents the product name.

Example:
products.insert({101, "Laptop"});
products.insert({102, "Mouse"});
products.insert({103, "Keyboard"});

The map stores:
Key	    Value
101	    Laptop
102	    Mouse
103	    Keyboard

Why use map?
Because every product must have a unique product ID.

For example:
products.insert({101, "Laptop"});
products.insert({101, "Desktop"});

The second insertion is rejected because key 101 already exists.
The map does not replace "Laptop" with "Desktop" when using insert().

Important operations
Operation	        Purpose
insert()	        Insert a product
find()	            Search using product ID
at()	            Access product name using ID
erase()	            Remove a product
size()	            Get the number of products


------------------------------
C. Searching for a product using ID
int searchId = 103;
auto productIt = products.find(searchId);

The find() function searches for key 103.

It returns:
- An iterator to the matching element if found.
- products.end() if not found.

Check the result:
if (productIt != products.end())

Access the result:
productIt->first
productIt->second

Expression	Meaning
productIt->first	Product ID
productIt->second	Product name

For product ID 103, the output is:
Product ID: 103
Product Name: Keyboard

------------------------------
D. Understanding std::multimap
Declaration:
multimap<double, int> productPrices;

Here:
- double represents the product price.
- int represents the product ID.

Example:
productPrices.insert({55000, 101});
productPrices.insert({55000, 105});
productPrices.insert({1500, 103});

The multimap stores:
Price (key)	    Product ID (value)
1500	        103
55000	        101
55000	        105

Notice that two products have the same price.
This is why we use multimap instead of map.

What happens if we use map?
map<double, int> prices;
prices.insert({55000, 101});
prices.insert({55000, 105});

The second insertion is rejected because a normal map allows only one element for an equivalent key.
But multimap allows multiple elements with the same key.

------------------------------
E. Understanding equal_range()
This is the most important operation in this problem.
auto priceRange = productPrices.equal_range(searchPrice);

Suppose:
double searchPrice = 55000;

We want all products whose price is 55000.

equal_range() returns a pair of iterators:
pair<iterator, iterator>

The first iterator points to the first matching element.
The second iterator points just after the last matching element.

Conceptually:
Multimap price records
Price: 1500 → Product 103
Price: 12000 → Product 104

Matching range: 55000
First iterator
Price: 55000 → Product 101
Price: 55000 → Product 105
Second iterator: Points to the element after this matching range.

The returned pair contains:
priceRange.first
priceRange.second

We iterate through the matching range:
for (auto it = priceRange.first; it != priceRange.second; ++it)
{
    // Process matching products
}

Inside the loop:
it->first

Returns the price.
it->second

Returns the product ID.
To get the product name, we use:
products.at(productId)

This searches the product map using the ID and returns the corresponding product name.

------------------------------
F. Understanding std::set
Declaration:
set<string> categories;

The set stores unique category names.
Insertion:
categories.insert("Electronics");
categories.insert("Accessories");
categories.insert("Computer");
categories.insert("Electronics");

Even though "Electronics" is inserted twice, it appears only once.

The final categories are:
Accessories
Computer
Electronics

Why use set?
Because we only need unique categories. We do not need a separate mapped value.
The set also automatically maintains ascending order.

Important operations
Operation	        Purpose
insert()	        Insert a category
find()	            Search for a category
erase()	            Remove a category
size()	            Count unique categories

------------------------------
How All Three Containers Work Together
1. Product ID → Product name
std::map
Used to find product details using a unique ID.
101 → Laptop
102 → Mouse

2. Product price → Product ID
std::multimap
Used to retrieve multiple products with the same price.
55000 → 101
55000 → 105

3. Unique product categories
std::set
Used to maintain unique category names.
Accessories, Computer, Electronics, Gaming

The relationship between the containers is:
                  INVENTORY SYSTEM
                         |
          +--------------+--------------+
          |              |              |
          v              v              v
        map          multimap          set
          |              |              |
     Product ID       Price          Category
          |              |              |
     Product Name    Product ID      Unique Names

5. Important Interview Questions
Q1. Why do we use map for product IDs?
Because product IDs must be unique, and map maintains unique keys in sorted order.

Q2. Why do we use multimap for prices?
Because multiple products can have the same price. multimap allows duplicate keys.

Q3. Why do we use set for categories?
Because we need unique category names without storing any separate mapped values.

Q4. What is the difference between find() and equal_range()?
- find() returns an iterator to one matching element.
- equal_range() returns a pair of iterators covering all elements with an equivalent key.

Q5. What is the difference between map and multimap?
map	                        multimap
Unique keys	                Duplicate/equivalent keys allowed
One product per price key	Multiple products per price key
operator[] available	    operator[] unavailable

Q6. Does multimap guarantee insertion order for equal prices?
No. Do not rely on insertion order among equivalent keys.

Q7. What happens if we insert the same category twice into a set?
The second insertion is rejected because the category already exists.

Q8. Why are we using products.at(productId)?
Because the multimap gives us a product ID, and we use that ID to retrieve 
its product name from the map. at() throws std::out_of_range if the key does not exist.

------------------------------
6. Time Complexity
Let:
- n = number of products.
- k = number of products having the searched price.

Operation	                        Time complexity
Insert into map	                    O(log n)
Search product ID	                O(log n)
Insert into multimap	            O(log n)
Find matching price range	        O(log n)
Display all matching products	    O(k log n)
Insert into set	                    O(log n)
Display unique categories	        O(c)

Here, c is the number of unique categories.

Key takeaway: 
Choose an associative container based on the data relationship: 
map for unique keys, multimap when duplicate keys are required, 
and set when you need only unique values.

*/