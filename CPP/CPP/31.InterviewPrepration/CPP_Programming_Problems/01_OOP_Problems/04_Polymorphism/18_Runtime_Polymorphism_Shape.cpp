/*
Problem 18: Shape Calculator — Runtime Polymorphism
File: 18_Runtime_Polymorphism_Shape.cpp

Concepts: Abstract Classes, Pure Virtual Functions, Function Overriding, Runtime Polymorphism.

Problem Statement
Create a shape calculator that calculates the area of different geometric shapes.

Requirements
1. Create an abstract class Shape.
2. Declare a pure virtual function calculateArea().
3. Create derived classes Circle, Rectangle, and Triangle.
4. Override calculateArea() in every derived class.
5. Store objects using base-class pointers.
6. Calculate and display the area of each shape.
*/

#include <iostream>
#include <memory>
#include <vector>

class Shape {
  public:
    // Pure virtual function
    virtual double calculateArea() const = 0;

    // Virtual destructor
    virtual ~Shape() = default;
};

class Circle : public Shape {
  private:
    double radius;

  public:
    Circle(double r) : radius(r) {}

    double calculateArea() const override {
        return 3.14 * radius * radius;
    }
};

class Rectangle : public Shape {
  private:
    double length;
    double width;

  public:
    Rectangle(double l, double w) : length(l), width(w) {}

    double calculateArea() const override {
        return length * width;
    }
};

class Triangle : public Shape {
  private:
    double base;
    double height;

  public:
    Triangle(double b, double h) : base(b), height(h) {}

    double calculateArea() const override {
        return 0.5 * base * height;
    }
};

int main() {
    // Base-class pointers using unique_ptr
    std::vector<std::unique_ptr<Shape>> shapes;

    // Add Circle, Rectangle and Triangle objects
    shapes.push_back(std::make_unique<Circle>(5));
    shapes.push_back(std::make_unique<Rectangle>(10, 5));
    shapes.push_back(std::make_unique<Triangle>(8, 6));

    // Calculate and display areas
    for (const auto& shape : shapes) {
        std::cout << "Area: " << shape->calculateArea() << std::endl;
    }

    return 0;
}
/*
Expected Output:
Area: 78.5
Area: 50
Area: 24
*/