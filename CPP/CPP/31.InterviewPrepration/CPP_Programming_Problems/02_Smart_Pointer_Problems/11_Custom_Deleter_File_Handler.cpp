/*
Problem 11: Custom Deleter — File Handler
Concepts: unique_ptr, Custom Deleter, Lambda Expression, RAII, File Handling.

File: 11_Custom_Deleter_File_Handler.cpp

Problem Statement
Create a class or file-handling program that manages a dynamically opened file using std::unique_ptr with a custom deleter.

Requirements:
1. Open a file using std::fopen.
2. Create a std::unique_ptr to manage the file handle.
3. Implement a custom deleter that closes the file using std::fclose.
4. Write some data into the file.
5. Demonstrate automatic file closure when the smart pointer goes out of scope.
6. Display a message when the custom deleter is executed.
7. Explain why a custom deleter is needed for resources other than ordinary dynamically allocated objects.
*/


#include <iostream>
#include <memory>
#include <cstdio>

int main() {

    // Open a file in write mode
    FILE* file = std::fopen("employee.txt", "w");

    if (file == nullptr) {
        std::cout << "Unable to Open File" << std::endl;
        return 1;
    }

    std::cout << "File Opened Successfully" << std::endl;

    // Custom deleter using a lambda expression
    auto fileDeleter = [](FILE* file) {
        if (file != nullptr) {
            std::cout << "Custom Deleter Called" << std::endl;
            std::fclose(file);
            std::cout << "File Closed Successfully" << std::endl;
        }
    };

    // unique_ptr manages the FILE resource
    std::unique_ptr<FILE, decltype(fileDeleter)> filePtr(
        file, fileDeleter
    );

    // Write data into the file
    std::fprintf(filePtr.get(), "Employee ID: 101\n");
    std::fprintf(filePtr.get(), "Employee Name: John\n");
    std::fprintf(filePtr.get(), "Department: Software\n");

    std::cout << "Data Written Successfully" << std::endl;

    std::cout << "\n--- Leaving Main Scope ---" << std::endl;

    // filePtr automatically invokes the custom deleter
    // when it goes out of scope.

    return 0;
}
/*
Output:
File Opened Successfully
Data Written Successfully

--- Leaving Main Scope ---
Custom Deleter Called
File Closed Successfully


The file employee.txt will contain:
Employee ID: 101
Employee Name: John
Department: Software

----------------------------------------------
A. Why do we need a custom deleter?
Normally, unique_ptr uses delete to destroy dynamically allocated objects.

Example:
std::unique_ptr<int> ptr(new int(100));
When ptr goes out of scope, it automatically performs the equivalent of:
delete ptr;


But not every resource is allocated using new.

For example, a file opened using:
FILE* file = std::fopen("employee.txt", "w");

must be released using:
std::fclose(file);

Using delete on a FILE* returned by fopen() is incorrect.

Therefore, we provide a custom deleter that tells unique_ptr how to release 
this particular resource.

-----------------------------------------------

B. What is a custom deleter?
A custom deleter is a user-defined function or callable object that specifies 
how a smart pointer should release its managed resource.

In our program:
auto fileDeleter = [](FILE* file) {
    if (file != nullptr) {
        std::cout << "Custom Deleter Called" << std::endl;
        std::fclose(file);
        std::cout << "File Closed Successfully" << std::endl;
    }
};

This lambda performs three operations:
1. Checks whether the file pointer is valid.
2. Prints a message.
3. Closes the file using std::fclose().

--------------------------------------------------

C. Why do we use decltype(fileDeleter)?
Look at this declaration:
std::unique_ptr<FILE, decltype(fileDeleter)> filePtr(
    file, fileDeleter
);

The normal declaration of unique_ptr is:
std::unique_ptr<DataType> pointer;

But when using a custom deleter, we specify its type as the second template argument:
std::unique_ptr<DataType, DeleterType> pointer;

In our program:
- FILE is the managed resource type.
- decltype(fileDeleter) obtains the type of the lambda expression.
- file is the resource being managed.
- fileDeleter is the deleter instance.

Why decltype?
A lambda expression has a unique compiler-generated type. 
We generally cannot write that type ourselves.

decltype(fileDeleter) tells the compiler to obtain the type of the fileDeleter variable.
-----------------------------------------------

D. What does filePtr.get() do?
std::fprintf(filePtr.get(), "Employee ID: 101\n");
get() returns the raw pointer managed by unique_ptr.
It does not transfer or release ownership.
We use it here because std::fprintf() expects a FILE*, not a unique_ptr.

------------------------------------------------

E. How does automatic file closure happen?
At the end of main():
return 0;

The local filePtr goes out of scope.
Its destructor is called automatically, and the destructor invokes the custom deleter.

The custom deleter calls:
std::fclose(file);

Therefore, we do not need to manually close the file.
This is an example of RAII (Resource Acquisition Is Initialization).


----------------------------------------

Q1. What is a custom deleter in C++?
A custom deleter is a user-defined cleanup operation provided to a smart pointer to 
release a resource correctly.

Q2. Why do we need a custom deleter with FILE*?
Because a file opened using fopen() must be closed using fclose(), not delete.

Q3. Can we use a lambda expression as a custom deleter?
Yes. A lambda can define the cleanup operation and be passed to unique_ptr.

Q4. What is decltype used for here?
It obtains the compiler-generated type of the lambda variable so that we can specify 
the correct deleter type in unique_ptr.

Q5. What happens when filePtr goes out of scope?
Its destructor automatically invokes the custom deleter, which closes the file.

Q6. Does get() transfer ownership?
No. It only returns the raw pointer. The unique_ptr continues to own the resource.

Q7. What is RAII?
RAII stands for Resource Acquisition Is Initialization. 
It connects resource lifetime to object lifetime so that resources are released automatically 
when their managing objects are destroyed.

Q8. Can shared_ptr also use a custom deleter?
Yes. Both unique_ptr and shared_ptr support custom deleters, although their deleter types 
are specified differently.

8. Important Concepts to Remember
- unique_ptr provides exclusive ownership of the file handle.
- decltype() obtains the lambda's type.
- get() provides access to the raw pointer without transferring ownership.
- The custom deleter uses fclose() instead of delete.
- RAII ensures automatic cleanup when the smart pointer goes out of scope.

Important: Smart pointers manage object lifetime, but resources such as files, sockets, 
and operating-system handles need their own cleanup functions. 

A custom deleter teaches the smart pointer how to release those resources correctly.
*/