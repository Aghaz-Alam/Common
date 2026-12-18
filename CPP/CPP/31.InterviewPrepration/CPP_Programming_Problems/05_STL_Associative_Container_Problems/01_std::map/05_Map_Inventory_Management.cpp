/*
Problem 5: Inventory Management System
File: 05_Map_Inventory_Management.cpp

Concepts: std::map, Key-Value Management, Insertion, Updating, Searching, Erasing.

Problem Statement
Create an inventory management system using std::map.

Requirements
1. Store product IDs and available quantities.
2. Add new products.
3. Increase or decrease product quantities.
4. Search for a product using its ID.
5. Prevent stock quantities from becoming negative.
6. Remove products whose stock reaches zero.
7. Display all available products.
*/

#include <iostream>
#include <map>

int main() {

    // 1. Create a map to store Product ID and Quantity
    std::map<int, int> inventory;

    // 2. Add new products
    inventory.insert({101, 50});
    inventory.insert({102, 30});
    inventory.insert({103, 20});
    inventory.emplace(104, 40);
    inventory.emplace(105, 10);

    // 3. Display initial inventory
    std::cout << "Initial Inventory:\n";

    for (const auto& product : inventory) {
        std::cout << "Product ID: " << product.first
                  << ", Quantity: " << product.second << '\n';
    }

    // 4. Search for a product using its ID
    int searchID = 103;

    auto it = inventory.find(searchID);

    std::cout << "\nSearching for Product ID: "
              << searchID << '\n';

    if (it != inventory.end()) {
        std::cout << "Product found!\n";
        std::cout << "Available Quantity: "
                  << it->second << '\n';
    } else {
        std::cout << "Product not found!\n";
    }

    // 5. Increase product quantity
    int increaseID = 101;
    int increaseQuantity = 20;

    it = inventory.find(increaseID);

    if (it != inventory.end()) {
        it->second += increaseQuantity;

        std::cout << "\nStock increased for Product ID "
                  << increaseID << '\n';
        std::cout << "Updated Quantity: "
                  << it->second << '\n';
    } else {
        std::cout << "\nProduct not found. Cannot increase stock.\n";
    }

    // 6. Decrease product quantity
    int decreaseID = 102;
    int decreaseQuantity = 10;

    it = inventory.find(decreaseID);

    if (it != inventory.end()) {

        if (decreaseQuantity <= it->second) {
            it->second -= decreaseQuantity;

            std::cout << "\nStock decreased for Product ID "
                      << decreaseID << '\n';
            std::cout << "Updated Quantity: "
                      << it->second << '\n';

            // Remove product if stock reaches zero
            if (it->second == 0) {
                inventory.erase(it);

                std::cout << "Product ID " << decreaseID
                          << " removed because stock is zero.\n";
            }

        } else {
            std::cout << "\nInsufficient stock for Product ID "
                      << decreaseID << '\n';
            std::cout << "Available Quantity: "
                      << it->second << '\n';
        }

    } else {
        std::cout << "\nProduct not found. Cannot decrease stock.\n";
    }

    // 7. Demonstrate prevention of negative stock
    int invalidDecreaseID = 103;
    int invalidDecreaseQuantity = 25;

    it = inventory.find(invalidDecreaseID);

    if (it != inventory.end()) {

        if (invalidDecreaseQuantity <= it->second) {
            it->second -= invalidDecreaseQuantity;
        } else {
            std::cout << "\nCannot decrease stock by "
                      << invalidDecreaseQuantity
                      << " for Product ID "
                      << invalidDecreaseID << ".\n";

            std::cout << "Available Quantity: "
                      << it->second << '\n';

            std::cout << "Stock cannot become negative.\n";
        }
    }

    // 8. Display final inventory
    std::cout << "\nFinal Inventory:\n";

    for (const auto& product : inventory) {
        std::cout << "Product ID: " << product.first
                  << ", Quantity: " << product.second << '\n';
    }

    // 9. Display total number of products
    std::cout << "\nTotal Available Products: "
              << inventory.size() << '\n';

    return 0;
}
/*
Initial Inventory:
Product ID: 101, Quantity: 50
Product ID: 102, Quantity: 30
Product ID: 103, Quantity: 20
Product ID: 104, Quantity: 40
Product ID: 105, Quantity: 10

Searching for Product ID: 103
Product found!
Available Quantity: 20

Stock increased for Product ID 101
Updated Quantity: 70

Stock decreased for Product ID 102
Updated Quantity: 20

Cannot decrease stock by 25 for Product ID 103.
Available Quantity: 20
Stock cannot become negative.

Final Inventory:
Product ID: 101, Quantity: 70
Product ID: 102, Quantity: 20
Product ID: 103, Quantity: 20
Product ID: 104, Quantity: 40
Product ID: 105, Quantity: 10

Total Available Products: 5
*/