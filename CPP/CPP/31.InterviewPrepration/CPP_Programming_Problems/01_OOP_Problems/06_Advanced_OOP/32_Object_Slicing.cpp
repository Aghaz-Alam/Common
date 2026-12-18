/*
Problem 32: Object Slicing — Base and Derived Classes
File: 32_Object_Slicing.cpp

Concepts: Object Slicing, Inheritance, Base-Class Objects, Polymorphism.

Problem Statement
Create a base and derived class to demonstrate object slicing.

Requirements
1. Create a base class Animal with a member function sound().
2. Create a derived class Dog with an additional member and an overridden sound() function.
3. Create a Dog object.
4. Assign the derived object to a base-class object by value.
5. Demonstrate how the derived-class-specific portion is sliced off.
6. Compare the behavior with passing the object through a base-class reference or pointer.
*/


/*
Problem 32: Object Slicing — Base and Derived Classes
File: 32_Object_Slicing.cpp

Concepts: Object Slicing, Inheritance, Polymorphism.
*/

#include <iostream>
#include <string>

class Animal {
  public:
    std::string name;

    Animal(std::string name) : name(name) {}

    virtual void sound() const {
        std::cout << "Animal makes a sound" << std::endl;
    }

    virtual ~Animal() {}
};

class Dog : public Animal {
  public:
    std::string breed;

    Dog(std::string name, std::string breed) : Animal(name), breed(breed) {}

    void sound() const override {
        std::cout << "Dog barks: Woof Woof!" << std::endl;
    }

    void displayBreed() const {
        std::cout << "Dog Breed: " << breed << std::endl;
    }
};

int main() {
    // Create a Dog object
    Dog dog("Tommy", "Labrador");

    // Object Slicing
    Animal animal = dog;

    std::cout << "--- Original Dog Object ---" << std::endl;
    std::cout << "Animal Name: " << dog.name << std::endl;
    dog.displayBreed();
    dog.sound();

    std::cout << "\n--- After Object Slicing ---" << std::endl;
    std::cout << "Animal Name: " << animal.name << std::endl;
    animal.sound();

    std::cout << "\n--- Using Base-Class Reference ---" << std::endl;
    Animal& animalReference = dog;
    animalReference.sound();

    std::cout << "\n--- Using Base-Class Pointer ---" << std::endl;
    Animal* animalPointer = &dog;
    animalPointer->sound();

    return 0;
}

