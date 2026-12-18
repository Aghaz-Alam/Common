/*
Problem 28: Composition — Car and Engine
File: 28_Composition_Car_Engine.cpp

Concepts: Composition, Has-A Relationship, Object Lifetime, Member Object.

Problem Statement
Create a Car class that contains an Engine object using composition.

Requirements
1. Create an Engine class with engine number and capacity.
2. Create a Car class containing an Engine object as a member.
3. Initialize the engine using the Car constructor's member initializer list.
4. Implement functions to start the engine and display car details.
5. Demonstrate that the engine is part of the car's lifetime.
6. Demonstrate constructor and destructor execution order.
*/

#include <iostream>
#include <string>

class Engine {
  private:
    int engineNumber;
    double capacity;

  public:
    // Parameterized constructor
    Engine(int engineNumber, double capacity):engineNumber(engineNumber), capacity(capacity) {
        std::cout << "Engine Constructor Called" << std::endl;
    }

    // Start engine
    void start() const {
        std::cout << "Engine Started" << std::endl;
    }

    // Display engine details
    void display() const {
        std::cout << "Engine Number: " << engineNumber << std::endl;
        std::cout << "Engine Capacity: " << capacity << " CC" << std::endl;
    }

    // Destructor
    ~Engine() {
        std::cout << "Engine Destructor Called" << std::endl;
    }
};

class Car {
  private:
    std::string carName;
    Engine engine;

  public:
    // Constructor using member initializer list
    Car(std::string carName, int engineNumber, double capacity):carName(carName), engine(engineNumber, capacity) {
        std::cout << "Car Constructor Called" << std::endl;
    }

    // Start engine
    void startEngine() const {
        engine.start();
    }

    // Display car details
    void display() const {
        std::cout << "Car Name: " << carName << std::endl;
        engine.display();
    }

    // Destructor
    ~Car() {
        std::cout << "Car Destructor Called" << std::endl;
    }
};

int main() {
    {
        // Create Car object
        Car car("BMW", 101, 2000);

        std::cout << "\n--- Car Details ---" << std::endl;
        car.display();

        std::cout << "\n--- Starting Car ---" << std::endl;
        car.startEngine();

        std::cout << "\n--- Leaving Scope ---" << std::endl;
    }

    return 0;
}
/*
Expected Output:
Engine Constructor Called
Car Constructor Called

--- Car Details ---
Car Name: BMW
Engine Number: 101
Engine Capacity: 2000 CC

--- Starting Car ---
Engine Started

--- Leaving Scope ---
Car Destructor Called
Engine Destructor Called
*/