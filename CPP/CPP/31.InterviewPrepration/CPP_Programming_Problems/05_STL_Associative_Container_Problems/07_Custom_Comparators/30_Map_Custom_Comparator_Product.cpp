/*
Problem 30: Product Sorting by Price
File: 30_Map_Custom_Comparator_Product.cpp

Concepts: Custom Comparator, std::map, Key Ordering, Function Objects.

Problem Statement
Create a product management system that stores products in a map ordered by product price in descending order.

Requirements
1. Create a Product structure containing price and product name.
2. Use product price as the map key.
3. Implement a custom comparator for descending price order.
4. Insert multiple products.
5. Handle products having identical prices.
6. Display products in descending price order.
*/

#include <iostream>
#include <map>
#include <string>
// Step 1: Create Product structure
struct Product{
    double price;
    std::string name;
    Product(double productPrice, std::string productName): price(productPrice), name(productName)
    {
    }
};

// Step 2: Create custom comparator
struct DescendingPrice{
    bool operator()(double a, double b) const
    {
        return a > b;
    }
};
int main(){
    // Step 3: Create a multimap
    // Key   -> Product price
    // Value -> Product name
    std::multimap<double, std::string, DescendingPrice> products;

    // Step 4: Create product objects
    Product p1(25000, "Laptop");
    Product p2(15000, "Smartphone");
    Product p3(5000, "Headphones");
    Product p4(25000, "Gaming Laptop");
    Product p5(10000, "Smartwatch");
    Product p6(15000, "Tablet");
    Product p7(30000, "Monitor");

    // Step 5: Insert products into multimap
    products.insert(std::make_pair(p1.price, p1.name));
    products.insert(std::make_pair(p2.price, p2.name));
    products.insert(std::make_pair(p3.price, p3.name));
    products.insert(std::make_pair(p4.price, p4.name));
    products.insert(std::make_pair(p5.price, p5.name));
    products.insert(std::make_pair(p6.price, p6.name));
    products.insert(std::make_pair(p7.price, p7.name));

    // Step 6: Display products in descending price order
    std::cout << "Products Sorted by Price (Descending):\n";
    std::cout << "-----------------------------------------\n";
    for (auto it = products.begin(); it != products.end(); ++it)
    {
        std::cout << "Price: " << it->first << " | Product: " << it->second << '\n';
    }
    return 0;
}
/*
Expected Output
Products Sorted by Price (Descending):
-----------------------------------------
Price: 30000 | Product: Monitor
Price: 25000 | Product: Laptop
Price: 25000 | Product: Gaming Laptop
Price: 15000 | Product: Smartphone
Price: 15000 | Product: Tablet
Price: 10000 | Product: Smartwatch
Price: 5000 | Product: Headphones

The prices are displayed in descending order. 
Both products priced at 25000 and both products priced at 15000 are preserved.

Note: The relative order of products having identical prices is not guaranteed to match 
their insertion order.

---------------------------------
A. Creating the Product structure
struct Product{
    double price;
    std::string name;
    Product(double productPrice, std::string productName): price(productPrice), name(productName)
    {
    }
};

We create a user-defined structure containing:
Member	Data type	    Purpose
price	double	        Product price
name	std::string	    Product name

Example:
Product p1(25000, "Laptop");

This creates a product object with price 25000 and name "Laptop".

---------------------------------
B. Creating the custom comparator
struct DescendingPrice{
    bool operator()(double a, double b) const{
        return a > b;
    }
};

This is a function object (functor).
Its responsibility is to compare two product prices.

For example:
DescendingPrice compare;
std::cout << compare(30000, 25000);

Output:
1

Because 30000 > 25000 is true.
The comparator tells the associative container to order higher prices before lower prices.

---------------------------------
C. Why use multimap instead of map?
This is the most important design decision in this problem.

Consider:
std::map<double, std::string, DescendingPrice> products;

Suppose we insert:
products.insert(std::make_pair(25000, "Laptop"));
products.insert(std::make_pair(25000, "Gaming Laptop"));

A normal map does not accept both records because the keys are equivalent.

The second product would not be inserted.

To preserve both products, use:
std::multimap<double, std::string, DescendingPrice> products;

A multimap allows multiple products to share the same price.
Container	    Duplicate prices
std::map	    Not allowed
std::multimap	Allowed

---------------------------------
D. Understanding the comparator inside multimap
std::multimap<double, std::string, DescendingPrice> products;

The template parameters are:
1. double — key type (price).
2. std::string — mapped value type (product name).
3. DescendingPrice — custom comparison rule.

The comparator is used to order the keys, not the product names.

---------------------------------
E. Inserting products
products.insert(std::make_pair(p1.price, p1.name));

Here:
- p1.price becomes the key.
- p1.name becomes the value.
- make_pair() creates a key-value pair.
- insert() adds that pair to the multimap.
We repeat this for all product objects.

---------------------------------
F. Displaying products
for (auto it = products.begin();it != products.end(); ++it)
{
    std::cout << it->first << " " << it->second << '\n';
}

Remember:
- it->first accesses the price.
- it->second accesses the product name.
- The comparator automatically maintains descending price order.
No manual sorting is required.

---------------------------------
4. How Are Duplicate Prices Handled?
Consider these products:
Product	            Price
Laptop	            25000
Gaming Laptop	    25000
Smartphone	        15000
Tablet	            15000
Monitor	            30000

The multimap stores all five records.
Descending price order
Monitor     30000

Laptop
25000

Gaming Laptop
25000

Smartphone
15000

Tablet
15000

Both products with identical prices are retained because multimap allows duplicate keys.

---------------------------------
5. Requirement Verification
Requirement                                 	Implementation
1. Product structure with price and name	    struct Product
2. Product price as key	                        multimap<double, string, ...>
3. Custom descending comparator	                DescendingPrice
4. Insert multiple products	                    products.insert()
5. Handle identical prices	                    std::multimap
6. Display descending price order	            Iterate from begin() to end()

All 6 requirements satisfied

---------------------------------
6. Time Complexity
Let n be the number of products.
Operation	                    Time complexity
Insert one product	            O(log n)
Insert n products	            O(n log n)
Display all products	        O(n)
Compare two prices	            O(1)

---------------------------------
1. Why do we use multimap instead of map in this problem?
Because multiple products can have identical prices. multimap allows duplicate keys.

2. What is the role of the custom comparator?
It determines how product prices are ordered. Here, higher prices appear before lower prices.

3. Does the comparator sort product names?
No. It compares only the price keys. Product names are mapped values.

4. What happens if two products have the same price?
Both are stored in the multimap because duplicate keys are allowed.

5. Can we use std::greater<double> instead of a custom comparator?
Yes.
std::multimap<double, std::string, std::greater<double>> products;

This also sorts prices in descending order. 
However, the problem specifically asks us to implement a function object.

6. What is the difference between map and multimap?
- map stores unique keys.
- multimap allows duplicate keys.
- Both maintain sorted key order according to their comparator.


7. Can we sort products by price and then product name?
Yes. We would need a different data structure or a composite key with a comparator 
that checks both price and name.

8. Important Learning Point: Problem 29 vs Problem 30
Feature	                Problem 29	            Problem 30
Container	            set	                    multimap
Stored data	            Employee objects	    Price-name pairs
Comparator compares	    Employee objects	    Product prices
Primary sorting	        Salary descending	    Price descending
Secondary sorting	    Employee ID ascending	Not required
Duplicate handling	    Comparator equivalence	Duplicate price keys allowed

One important correction to remember: The original problem statement says std::map, 
but its requirement to preserve multiple products with identical prices conflicts with 
the unique-key rule of map. Using std::multimap is the appropriate solution to satisfy 
all six requirements.
*/