//Problem 2: Runtime Polymorphism - Vehicle Management System
/*
Concepts: Inheritance, Virtual Functions, Pure Virtual Functions, Abstract Classes, Smart Pointers, STL Vector.
Problem Statement
You are tasked with creating a vehicle management system that demonstrates runtime polymorphism using C++.
->Vehicle example
->Create an abstract base class Vehicle.
 
->Implement:
- Virtual function start()
- Virtual function stop()
- Pure virtual function fuelType()
- Virtual destructor
->Derive:
- Car
- Bike
- Truck
->Store all objects using:
  std::vector<std::unique_ptr<Vehicle>>
 
->Call their functions using base-class pointers.
*/
#include <iostream>
#include <memory>
#include <vector>

class Vehicle{
  public:
    virtual void start(){
        // Implementation
        std::cout << "Vehicle Started" << std::endl;
    }

    virtual void stop(){
        // Implementation
        std::cout << "Vehicle Stopped" << std::endl;    
    }

    virtual void fuelType() = 0;

    virtual ~Vehicle(){
        // Virtual destructor
        std::cout << "Vehicle Destructor Called" << std::endl;
    };
};

class Car : public Vehicle{
  public:
    // Override required functions
    void start() override {
        std::cout << "Car Started" << std::endl;
    }

    void stop() override {
        std::cout << "Car Stopped" << std::endl;
    }

    void fuelType() override {
        std::cout << "Fuel Type: Petrol" << std::endl;
    }           
};

class Bike : public Vehicle{
  public:
    // Override required functions
    void start() override {
        std::cout << "Bike Started" << std::endl;
    }

    void stop() override {
        std::cout << "Bike Stopped" << std::endl;
    }

    void fuelType() override {
        std::cout << "Fuel Type: Petrol" << std::endl;
    }
};

class Truck : public Vehicle{
   public:
    // Override required functions
    void start() override {
        std::cout << "Truck Started" << std::endl;
    }

    void stop() override {
        std::cout << "Truck Stopped" << std::endl;
    }

    void fuelType() override {
        std::cout << "Fuel Type: Diesel" << std::endl;
    }
};

int main(){
    std::vector<std::unique_ptr<Vehicle>> vehicles;

    // Add Car, Bike and Truck objects
    vehicles.push_back(std::make_unique<Car>());
    vehicles.push_back(std::make_unique<Bike>());
    vehicles.push_back(std::make_unique<Truck>());

    // Iterate through the vector
    for(const auto& vehicle : vehicles) {
        std::cout << "--- " << typeid(*vehicle).name() << " ---" << std::endl;
        vehicle->start();
        vehicle->stop();
        vehicle->fuelType();
        std::cout << std::endl;
    }                               
    
    return 0;
}
/*
Expected Output
--- Car ---
Car Started
Fuel Type: Petrol
Car Stopped

--- Bike ---
Bike Started
Fuel Type: Petrol
Bike Stopped

--- Truck ---
Truck Started
Fuel Type: Diesel
Truck Stopped


Interview Discussion
- Why is `Vehicle` an abstract class?
- What is the difference between virtual and pure virtual functions?
- Why do we need a virtual destructor?
- How does runtime polymorphism work?
- Why are we using `unique_ptr` instead of raw pointers?
- Why can `unique_ptr` be stored in a vector?
*/

