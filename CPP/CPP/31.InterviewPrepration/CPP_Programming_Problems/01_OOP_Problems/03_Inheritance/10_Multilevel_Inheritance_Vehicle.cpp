/*
Problem 10: Vehicle Hierarchy — Multilevel Inheritance
File: 10_Multilevel_Inheritance_Vehicle.cpp

Concepts: Multilevel Inheritance, Inheritance Chain, Constructor Execution Order.

Problem Statement
Create a vehicle hierarchy using multilevel inheritance.

Requirements
1. Create a base class Vehicle containing brand and model.
2. Create a derived class Car containing the number of doors.
3. Create another derived class ElectricCar containing battery capacity.
4. Display all vehicle information.
5. Demonstrate constructor execution order across the inheritance hierarchy.
6. Demonstrate destructor execution order.
*/


#include <iostream>
#include <string>
using namespace std;

// Base Class
class Vehicle
{
protected:
    string brand;
    string model;

public:

    // Base Class Constructor
    Vehicle(string vehicleBrand, string vehicleModel)
    {
        brand = vehicleBrand;
        model = vehicleModel;

        cout << "Vehicle Constructor Called" << endl;
    }

    // Function to display vehicle details
    void displayVehicleDetails() const
    {
        cout << "Brand           : " << brand << endl;
        cout << "Model           : " << model << endl;
    }

    // Base Class Destructor
    ~Vehicle()
    {
        cout << "Vehicle Destructor Called" << endl;
    }
};

// First Derived Class
class Car : public Vehicle
{
protected:
    int numberOfDoors;

public:

    // Car Constructor
    Car(string vehicleBrand, string vehicleModel, int doors)
        : Vehicle(vehicleBrand, vehicleModel)
    {
        numberOfDoors = doors;

        cout << "Car Constructor Called" << endl;
    }

    // Function to display car details
    void displayCarDetails() const
    {
        displayVehicleDetails();

        cout << "Number of Doors : " << numberOfDoors << endl;
    }

    // Car Destructor
    ~Car()
    {
        cout << "Car Destructor Called" << endl;
    }
};

// Second Derived Class
class ElectricCar : public Car
{
private:
    double batteryCapacity;

public:

    // ElectricCar Constructor
    ElectricCar(string vehicleBrand, string vehicleModel,
                int doors, double battery)
        : Car(vehicleBrand, vehicleModel, doors)
    {
        batteryCapacity = battery;

        cout << "ElectricCar Constructor Called" << endl;
    }

    // Function to display complete electric car details
    void displayElectricCarDetails() const
    {
        cout << "\n===== Electric Car Details =====" << endl;

        displayCarDetails();

        cout << "Battery Capacity : "
             << batteryCapacity << " kWh" << endl;
    }

    // ElectricCar Destructor
    ~ElectricCar()
    {
        cout << "ElectricCar Destructor Called" << endl;
    }
};

int main()
{
    cout << "===== Creating Electric Car Object =====" << endl;

    ElectricCar car1("Tesla", "Model 3", 4, 75.0);

    cout << "\n===== Displaying Vehicle Information =====" << endl;

    car1.displayElectricCarDetails();

    cout << "\n===== Leaving Main Function =====" << endl;

    return 0;
}
/*
Expected Output:
===== Creating Electric Car Object =====
Vehicle Constructor Called
Car Constructor Called
ElectricCar Constructor Called

===== Displaying Vehicle Information =====

===== Electric Car Details =====
Brand           : Tesla
Model           : Model 3
Number of Doors : 4
Battery Capacity : 75 kWh

===== Leaving Main Function =====
ElectricCar Destructor Called
Car Destructor Called
Vehicle Destructor Called
*/