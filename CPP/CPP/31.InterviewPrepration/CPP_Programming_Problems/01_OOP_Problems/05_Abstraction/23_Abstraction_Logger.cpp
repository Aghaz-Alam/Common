/*
Problem 23: Logger System — Abstraction
File: 23_Abstraction_Logger.cpp

Concepts: Abstraction, Pure Virtual Functions, Abstract Base Classes, Runtime Polymorphism.

Problem Statement
Create a logging system that supports different logging destinations.

Requirements
1. Create an abstract class Logger.
2. Declare a pure virtual function logMessage().
3. Create derived classes ConsoleLogger and FileLogger.
4. Implement logging behavior in each derived class.
5. Use a common base-class interface to send messages.
6. Demonstrate how logging implementation can change without changing the calling code.
*/


#include <iostream>
#include <memory>
#include <vector>
#include <string>

class Logger {
  public:
    // Pure virtual function
    virtual void logMessage(const std::string& message) = 0;

    // Virtual destructor
    virtual ~Logger() = default;
};

class ConsoleLogger : public Logger {
  public:
    void logMessage(const std::string& message) override {
        std::cout << "Console Log: " << message << std::endl;
    }
};

class FileLogger : public Logger {
  public:
    void logMessage(const std::string& message) override {
        std::cout << "File Log: " << message << std::endl;
    }
};

int main() {
    // Base-class pointers using unique_ptr
    std::vector<std::unique_ptr<Logger>> loggers;

    // Add different logger objects
    loggers.push_back(std::make_unique<ConsoleLogger>());
    loggers.push_back(std::make_unique<FileLogger>());

    // Send messages using the common interface
    for (const auto& logger : loggers) {
        logger->logMessage("Application Started");
    }

    return 0;
}
/*
Expected Output:
Console Log: Application Started
File Log: Application Started
*/