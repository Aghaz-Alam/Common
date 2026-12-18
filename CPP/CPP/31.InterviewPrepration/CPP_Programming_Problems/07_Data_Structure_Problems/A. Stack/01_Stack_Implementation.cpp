//Problem 3: Generic Stack Implementation
/*
Concepts: Class Templates, STL Vector, Exception Handling.
Problem 3 : Generic Stack
->Implement a class template:
template<typename T>
class Stack
{
public:
    void push(const T& value);
    void pop();
    T& top();
    bool empty() const;
};

->Requirements:
1. Use std::vector internally.
2. Support different data types.
3. Handle empty-stack conditions.
4. Test with integers and strings.
*/

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

template<typename T>
class Stack{
  private:
    std::vector<T> elements;

  public:
    void push(const T& value){
        // Implement
        elements.push_back(value);
    }

    void pop(){
        // Implement empty-stack handling
        if (!elements.empty()) {
            elements.pop_back();
        } else {
            throw std::runtime_error("Stack is empty");
        }
    }

    T& top(){
        // Implement empty-stack handling
        if (!elements.empty()) {
            return elements.back();
        } else {
            throw std::runtime_error("Stack is empty");
        }
    }

    bool empty() const{
        // Implement
        return elements.empty();
    }
};

int main(){
    Stack<int> s1;

    s1.push(10);
    s1.push(20);
    s1.push(30);

    std::cout << s1.top() << '\n';

    s1.pop();

    std::cout << s1.top() << '\n';

    Stack<std::string> s2;

    s2.push("C++");
    s2.push("Templates");

    std::cout << s2.top() << '\n';

    return 0;
}
/*

Expected Output
30
20
Templates

Interview Discussion
- What is a class template?
Ans: A class template allows you to define a blueprint for a class that can operate 
with any data type. It enables generic programming by allowing the same class definition 
to work with different types without rewriting the code.   

- How does a template support multiple data types?
Ans: A template uses a placeholder type (e.g., `T`) that is specified when an instance of 
the class is created. This allows the same class definition to be used with different data types, 
enabling code reuse and flexibility.    

- Why are we using a vector internally?
Ans: We are using a vector internally because it provides dynamic array functionality, 
which is ideal for implementing a stack where elements are added and removed from the end.

- What happens when we call `pop()` on an empty stack?
Ans: When we call `pop()` on an empty stack, it results in undefined behavior or an exception 
being thrown, depending on the implementation. It's important to check if the stack is empty
before calling `pop()`.

- What is the difference between `top()` and `pop()`?
Ans: The `top()` function returns a reference to the top element of the stack without removing 
it, while the `pop()` function removes the top element from the stack.
*/



/*
01_Stack_Using_Array.cpp
Problem 1: Stack Implementation Using Array
File: 01_Stack_Using_Array.cpp

Concepts: Stack, Array, LIFO, Push, Pop, Peek, Overflow, Underflow.

Problem Statement

Implement a stack using an array without using STL stack.

Requirements
1. Create a Stack class.
2. Declare an array and a variable top.
3. Initialize top to indicate an empty stack.
4. Implement push() to insert an element.
5. Implement pop() to remove the top element.
6. Implement peek() to retrieve the top element.
7. Implement isEmpty() and isFull().
8. Handle stack overflow and underflow conditions.
9. Display all stack elements.
*/


/*
Problem 2: Stack Implementation Using Linked List
File: 02_Stack_Using_Linked_List.cpp

Concepts: Stack, Singly Linked List, Dynamic Memory, LIFO, Pointers.

Problem Statement

Implement a stack using a singly linked list.

Requirements
1. Create a Node structure containing data and a next pointer.
2. Create a Stack class.
3. Implement push() to insert a node at the beginning.
4. Implement pop() to remove the first node.
5. Implement peek() to retrieve the top element.
6. Implement isEmpty().
7. Display all elements from top to bottom.
8. Release dynamically allocated memory using a destructor.
*/



/*
Problem 3: Balanced Parentheses Checker
File: 03_Stack_Balanced_Parentheses.cpp

Concepts: Stack, String Processing, Matching Brackets, Push and Pop.

Problem Statement

Create a program to determine whether an expression contains balanced parentheses.

Requirements
1. Accept an expression containing (), {}, and [].
2. Traverse the expression character by character.
3. Push opening brackets onto a stack.
4. When a closing bracket appears, check the top element.
5. Remove matching opening brackets.
6. Display whether the expression is balanced.
7. Handle empty expressions and unmatched brackets.
*/

/*
Problem 4: Reverse a String Using Stack
File: 04_Stack_Reverse_String.cpp

Concepts: Stack, LIFO, Character Processing, String Reversal.

Problem Statement

Reverse a string using a stack.

Requirements
1. Accept a string.
2. Push every character onto a stack.
3. Pop characters one by one.
4. Construct the reversed string.
5. Display the original and reversed strings.
6. Handle spaces and special characters.



Problem 5: Next Greater Element
File: 05_Stack_Next_Greater_Element.cpp

Concepts: Stack, Monotonic Stack, Array Traversal, Searching.

Problem Statement

Find the next greater element for every element in an integer array.

Requirements
1. Create an integer array.
2. Traverse the array from right to left.
3. Use a stack to maintain candidate greater elements.
4. Remove elements that are smaller than or equal to the current element.
5. Find the next greater element for every array element.
6. Display -1 when no greater element exists.
Problem 6: Stock Span Problem
File: 06_Stack_Stock_Span.cpp

Concepts: Stack, Monotonic Stack, Stock Prices, Previous Greater Element.

Problem Statement

Calculate the stock span for each day's stock price.

Requirements
1. Create an array containing daily stock prices.
2. For every day, calculate the number of consecutive previous days whose prices were less than or equal to the current price.
3. Use a stack to store relevant indices.
4. Remove indices whose prices are less than or equal to the current price.
5. Store the calculated span.
6. Display the span for every day.
Problem 7: Infix to Postfix Conversion
File: 07_Stack_Infix_To_Postfix.cpp

Concepts: Stack, Operator Precedence, Associativity, Expression Conversion.

Problem Statement

Convert an infix mathematical expression into postfix notation.

Requirements
1. Accept an infix expression.
2. Support operators +, -, *, /, and ^.
3. Define operator precedence.
4. Handle opening and closing parentheses.
5. Use a stack to manage operators.
6. Generate the postfix expression.
7. Handle invalid expressions appropriately.
Problem 8: Evaluate Postfix Expression
File: 08_Stack_Evaluate_Postfix.cpp

Concepts: Stack, Expression Evaluation, Arithmetic Operations.

Problem Statement

Evaluate a postfix mathematical expression using a stack.

Requirements
1. Accept a postfix expression.
2. Read operands and push them onto the stack.
3. When an operator appears, pop the required operands.
4. Perform the arithmetic operation.
5. Push the result back onto the stack.
6. Display the final result.
7. Handle invalid expressions and division by zero.



Problem 9: Min Stack — Retrieve Minimum in O(1)
File: 09_Stack_Min_Stack.cpp

Concepts: Stack, Auxiliary Stack, Minimum Element, Time Complexity.

Problem Statement

Implement a special stack that supports retrieving the minimum element in constant time.

Requirements
1. Create a MinStack class.
2. Implement push() and pop().
3. Implement top() to retrieve the top element.
4. Implement getMin() to retrieve the minimum element.
5. Ensure getMin() works in O(1) time.
6. Use an auxiliary stack or another suitable approach.
7. Handle duplicate minimum values correctly.
*/