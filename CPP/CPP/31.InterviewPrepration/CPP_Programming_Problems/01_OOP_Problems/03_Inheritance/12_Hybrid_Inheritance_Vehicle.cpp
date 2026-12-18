/*
Problem 12: Hybrid Inheritance — Vehicle System
File: 12_Hybrid_Inheritance_Vehicle.cpp

Concepts: Hybrid Inheritance, Multiple Inheritance, Multilevel Inheritance, Diamond Problem.

Problem Statement
Create a vehicle hierarchy that demonstrates hybrid inheritance.

Requirements
1. Create a base class Vehicle.
2. Derive Car and Truck from Vehicle.
3. Create a derived class HybridVehicle that inherits from both Car and Truck.
4. Demonstrate the ambiguity caused by inheriting the same base class through multiple paths.
5. Resolve the ambiguity using virtual inheritance.
6. Verify that only one shared Vehicle base-class instance exists.
*/



#include <iostream>
#include <string>
using namespace std;

// Base Class
class Vehicle
{
public:
    string brand;

    Vehicle(string vehicleBrand)
    {
        brand = vehicleBrand;
        cout << "Vehicle Constructor Called" << endl;
    }

    void displayBrand() const
    {
        cout << "Vehicle Brand: " << brand << endl;
    }

    ~Vehicle()
    {
        cout << "Vehicle Destructor Called" << endl;
    }
};

// First Derived Class - Virtual Inheritance
class Car : virtual public Vehicle
{
public:
    int numberOfDoors;

    Car(string vehicleBrand, int doors)
        : Vehicle(vehicleBrand)
    {
        numberOfDoors = doors;
        cout << "Car Constructor Called" << endl;
    }

    ~Car()
    {
        cout << "Car Destructor Called" << endl;
    }
};

// Second Derived Class - Virtual Inheritance
class Truck : virtual public Vehicle
{
public:
    double loadCapacity;

    Truck(string vehicleBrand, double capacity)
        : Vehicle(vehicleBrand)
    {
        loadCapacity = capacity;
        cout << "Truck Constructor Called" << endl;
    }

    ~Truck()
    {
        cout << "Truck Destructor Called" << endl;
    }
};

// Derived Class - Hybrid Inheritance
class HybridVehicle : public Car, public Truck
{
public:
    string vehicleType;

    HybridVehicle(string vehicleBrand, int doors,
                  double capacity, string type)
        : Vehicle(vehicleBrand),
          Car(vehicleBrand, doors),
          Truck(vehicleBrand, capacity)
    {
        vehicleType = type;
        cout << "HybridVehicle Constructor Called" << endl;
    }

    void displayDetails() const
    {
        cout << "\n===== Hybrid Vehicle Details =====" << endl;

        // Only one shared Vehicle base class
        displayBrand();

        cout << "Number of Doors : " << numberOfDoors << endl;
        cout << "Load Capacity   : " << loadCapacity << " Tons" << endl;
        cout << "Vehicle Type    : " << vehicleType << endl;
    }

    void verifyVehicleInstance()
    {
        // Both paths refer to the same Vehicle base object
        Vehicle* carVehicle = static_cast<Car*>(this);
        Vehicle* truckVehicle = static_cast<Truck*>(this);

        cout << "\n===== Virtual Inheritance Verification =====" << endl;

        cout << "Vehicle address through Car path   : "
             << carVehicle << endl;

        cout << "Vehicle address through Truck path : "
             << truckVehicle << endl;

        if (carVehicle == truckVehicle)
        {
            cout << "Both paths point to the same Vehicle object." << endl;
        }
        else
        {
            cout << "Different Vehicle objects exist." << endl;
        }
    }

    ~HybridVehicle()
    {
        cout << "HybridVehicle Destructor Called" << endl;
    }
};

int main()
{
    cout << "===== Creating Hybrid Vehicle =====" << endl;

    HybridVehicle vehicle1("Tata", 4, 15.0, "Hybrid SUV");

    vehicle1.displayDetails();

    vehicle1.verifyVehicleInstance();

    cout << "\n===== Leaving Main Function =====" << endl;

    return 0;
}
/*
Expected Output:
===== Creating Smart Device =====
Camera Constructor Called
MusicPlayer Constructor Called
SmartDevice Constructor Called

===== Smart Device Information =====
Device Name      : SmartPhone X
Operating System : Android

===== Camera Operation =====
Photo captured successfully!
Camera Resolution: 108 MP

===== Music Player Operation =====
Playing music...
Audio Format: MP3

===== Leaving Main Function =====
SmartDevice Destructor Called
MusicPlayer Destructor Called
Camera Destructor Called
*/