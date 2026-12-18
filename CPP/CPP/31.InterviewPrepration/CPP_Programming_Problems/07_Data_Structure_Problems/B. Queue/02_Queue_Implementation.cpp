//Problem 3: Implement a Queue Using STL - C++14
/*
Concepts: Queue, FIFO, STL Container Adapters.

Problem Statement
Implement a queue using the STL `std::queue` container.
A queue follows the FIFO (First In, First Out) principle.

Question 3: Implement a Queue Using STL — C++14
requirement:
push(x)  Insert at rear                  O(1)
pop()  Remove from front          O(1)
front()  Access first element          O(1)
back()  Access last element          O(1)
empty()  Check whether empty          O(1)
size()  Return number of elements  O(1)

*/
#include <iostream>
#include <queue>
using namespace std;
class Queue {
  private:
    std::queue<int> q;  
  public:
    // Default constructor
    Queue() = default;
    // Disable copy operations
    Queue(const Queue&) = delete; 
    Queue& operator=(const Queue&) = delete;
    // Enable move operations
    Queue(Queue&&) = default; 
    Queue& operator=(Queue&&) = default; 
    // Insert element
    void push(int x) {
        q.push(x);
    }
    // Remove front element
    void pop() {
        q.pop();
    }
    // Access front element
    int front() {
        return q.front();
    }
    // Access back element
    int back() {
        return q.back();
    }
    // Check whether queue is empty
    bool empty() {
        return q.empty();
    }
    // Get queue size
    size_t size() {
        return q.size();
    }
    void display() {
        std::queue<int> temp = q; // Create a copy to display elements
        while (!temp.empty()) {
            std::cout << temp.front() << " ";
            temp.pop();
        }
        std::cout << std::endl;
    }
};

int main(){
    Queue q;

    // Insert elements: 10, 20, 30, 40
    q.push(10);
    q.push(20);
    q.push(30);
    q.push(40);
    
    cout << "Queue Elements: ";
    q.display();
    // Display front element
    std::cout << "Front Element: " << q.front() << std::endl;

    // Display back element
    std::cout << "Back Element: " << q.back() << std::endl;

    // Display queue size
    std::cout << "Queue Size: " << q.size() << std::endl;

    // Remove two elements
    cout << "\nAfter Removing Two Elements:\n";
    q.pop();
    q.pop();

    // Display the updated front and size
    std::cout << "Updated Front Element: " << q.front() << std::endl;
    std::cout << "Updated Queue Size: " << q.size() << std::endl;

    // Check whether queue is empty
    std::cout << "Queue Empty: " << (q.empty() ? "Yes" : "No") << std::endl;

    // Demonstrate move construction
    Queue q2(std::move(q));

    std::cout << "\nAfter Move - q size: " << q.size() << '\n';
    std::cout << "After Move - q2 size: " << q2.size() << '\n';

    return 0;
}
/*
Expected Output
Queue Elements Inserted
Queue Elements: 10 20 30 40 
Front Element: 10
Back Element: 40
Queue Size: 4

After Removing Two Elements:
Front Element: 30
Queue Size: 2
Queue Empty: No

After Move - q size: 0
After Move - q2 size: 2

Interview Discussion
- What is FIFO?
- What is the difference between stack and queue?
- Why is `std::queue` called a container adapter?
- Which container is used internally by default?
- Why is accessing the middle element not directly supported?
*/



