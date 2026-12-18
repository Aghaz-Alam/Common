/*
Problem 22: Database Connection — Abstraction
File: 22_Abstraction_Database_Connection.cpp

Concepts: Abstraction, Abstract Classes, Interface Design, Function Overriding.

Problem Statement
Create a database connection system that hides database-specific implementation details.

Requirements
1. Create an abstract class Database.
2. Declare pure virtual functions connect(), disconnect(), and executeQuery().
3. Create derived classes MySQLDatabase and PostgreSQLDatabase.
4. Implement database-specific behavior in each derived class.
5. Access the implementations through a base-class pointer.
6. Demonstrate how the user interacts with the common interface without knowing implementation details.
*/


#include <iostream>
#include <memory>
#include <vector>

class Database {
  public:
    // Pure virtual functions
    virtual void connect() = 0;
    virtual void disconnect() = 0;
    virtual void executeQuery() = 0;

    // Virtual destructor
    virtual ~Database() = default;
};

class MySQLDatabase : public Database {
  public:
    void connect() override {
        std::cout << "Connecting to MySQL Database..." << std::endl;
    }

    void disconnect() override {
        std::cout << "Disconnecting from MySQL Database..." << std::endl;
    }

    void executeQuery() override {
        std::cout << "Executing MySQL Query..." << std::endl;
    }
};

class PostgreSQLDatabase : public Database {
  public:
    void connect() override {
        std::cout << "Connecting to PostgreSQL Database..." << std::endl;
    }

    void disconnect() override {
        std::cout << "Disconnecting from PostgreSQL Database..." << std::endl;
    }

    void executeQuery() override {
        std::cout << "Executing PostgreSQL Query..." << std::endl;
    }
};

int main() {
    // Base-class pointers using unique_ptr
    std::vector<std::unique_ptr<Database>> databases;

    // Add database objects
    databases.push_back(std::make_unique<MySQLDatabase>());
    databases.push_back(std::make_unique<PostgreSQLDatabase>());

    // Access database implementations through common interface
    for (const auto& database : databases) {
        database->connect();
        database->executeQuery();
        database->disconnect();

        std::cout << std::endl;
    }

    return 0;
}
/*
Expected Output:
Connecting to MySQL Database...
Executing MySQL Query...
Disconnecting from MySQL Database...

Connecting to PostgreSQL Database...
Executing PostgreSQL Query...
Disconnecting from PostgreSQL Database...
*/