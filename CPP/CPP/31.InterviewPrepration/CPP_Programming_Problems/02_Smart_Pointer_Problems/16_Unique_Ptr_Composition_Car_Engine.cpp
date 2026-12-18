/*
Problem 16: Smart Pointers and Composition — Car and Engine
Concepts: unique_ptr, Composition, RAII, Ownership, Object Lifetime.

File: 16_Unique_Ptr_Composition_Car_Engine.cpp

Problem Statement
Create a Car class that manages an Engine object using std::unique_ptr.

Requirements:
1. Create an Engine class containing engine number and capacity.
2. Create a Car class containing std::unique_ptr<Engine>.
3. Initialize the Engine object using std::make_unique inside the Car constructor.
4. Implement functions to start the engine and display car details.
5. Demonstrate that the Car exclusively owns the Engine object.
6. Demonstrate move construction of the Car object.
7. Explain how unique_ptr implements exclusive ownership in Composition.
*/


/*
Problem 16: Smart Pointers and Composition — Car and Engine
File: 16_Unique_Ptr_Composition_Car_Engine.cpp

Concepts:
unique_ptr, Composition, RAII, Exclusive Ownership,
Move Constructor, Object Lifetime
*/

#include <iostream>
#include <memory>
#include <string>

class Engine {
private:
    int engineNumber;
    float capacity;

public:
    Engine(int number, float capacity): engineNumber(number), capacity(capacity) {
        std::cout << "Engine " << engineNumber << " created\n";
    }

    void start() const {
        std::cout << "Engine " << engineNumber << " started successfully\n";
    }

    void display() const {
        std::cout << "Engine Number: " << engineNumber << '\n';
        std::cout << "Engine Capacity: " << capacity << " L\n";
    }

    ~Engine() {
        std::cout << "Engine " << engineNumber << " destroyed\n";
    }
};

class Car {
private:
    std::string model;
    std::unique_ptr<Engine> engine;

public:
    // Constructor
    Car(const std::string& model, int engineNumber,float capacity)
        : model(model), engine(std::make_unique<Engine>(engineNumber, capacity)) {
        std::cout << "Car " << model << " created\n";
    }

    // Start the engine
    void startCar() const {
        if (engine) {
            std::cout << model << " is starting...\n";
            engine->start();
        } else {
            std::cout << model << " has no engine\n";
        }
    }

    // Display car details
    void displayCar() const {
        std::cout << "\nCar Model: " << model << '\n';

        if (engine) {
            engine->display();
        } else {
            std::cout << "Engine is not available\n";
        }
    }

    // Move constructor
    Car(Car&& other) noexcept
        : model(std::move(other.model)),
          engine(std::move(other.engine)) {
        std::cout << "\nCar ownership moved\n";
    }

    // Copy operations are not allowed
    Car(const Car&) = delete;
    Car& operator=(const Car&) = delete;

    // Move assignment
    Car& operator=(Car&& other) noexcept {
        if (this != &other) {
            model = std::move(other.model);
            engine = std::move(other.engine);
        }
        return *this;
    }

    ~Car() {
        std::cout << "Car " << model << " destroyed\n";
    }
};

int main() {
    Car car1("BMW", 101, 2.0);

    car1.displayCar();
    car1.startCar();

    std::cout << "\nMoving car1 into car2...\n";

    Car car2(std::move(car1));

    std::cout << "\nAfter move:\n";

    car1.displayCar();
    car2.displayCar();

    car2.startCar();

    return 0;
}
/*
Engine 101 created
Car BMW created

Car Model: BMW
Engine Number: 101
Engine Capacity: 2 L
BMW is starting...
Engine 101 started successfully

Moving car1 into car2...

Car ownership moved

After move:

Car Model: 
Engine is not available

Car Model: BMW
Engine Number: 101
Engine Capacity: 2 L
BMW is starting...
Engine 101 started successfully
Car BMW destroyed
Engine 101 destroyed
Car  destroyed

------------------------------------------
A. What is Composition?
Composition is a relationship where one class contains and manages an object of 
another class as one of its parts.

Here:
- Car is the whole object.
- Engine is a part of the Car.
- The Car creates and owns its Engine.
- The Engine's lifetime is tied to the Car's ownership.
For example:
class Car {
private:
    std::unique_ptr<Engine> engine;
};

This means the Car contains an Engine through a smart pointer.


-------------------------------------------
Q1. Why is unique_ptr suitable for Composition?
Because Composition represents a whole-part relationship, and unique_ptr gives 
the containing object exclusive ownership of the contained resource.

Q2. Can two Cars own the same Engine using unique_ptr?
No. A unique_ptr cannot be copied. Ownership must be transferred from one owner to another 
using std::move().

Q3. What happens to the Engine when the Car is destroyed?
The Car's unique_ptr member is destroyed, and the Engine is automatically deleted if that 
pointer owns it.

Q4. Does std::move() move the Engine object itself?
No. It enables the transfer of ownership of the unique_ptr. 
The dynamically allocated Engine remains at the same memory address.

Q5. Why did we delete the copy constructor?
Because a Car containing a unique_ptr cannot be copied. 
Deleting the copy constructor and copy assignment operator makes this restriction explicit.

Q6. What is the difference between Composition and Aggregation?
- Composition: the containing object owns the part, and its lifetime is tied to that ownership.
- Aggregation: the containing object refers to a separate object without owning its lifetime.

Q7. Why is the Car still valid after moving from it?
A moved-from object remains valid and can be destroyed or assigned a new value. 
However, its previous Engine ownership has been transferred.

Key takeaway: In this example, Car exclusively owns Engine through std::unique_ptr. 
When the Car is moved, Engine ownership transfers to the destination Car. 
When that destination Car is destroyed, the Engine is automatically destroyed through RAII.
*/