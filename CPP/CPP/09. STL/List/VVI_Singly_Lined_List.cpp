//Thread Safe Singly Linked List
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

using namespace std;


// ============================================================
// 1. NODE STRUCTURE
// ============================================================

template <typename T>
struct Node
{
    T data;             // Stores the actual value
    Node<T>* next;      // Points to the next node in the list

    // Constructor: initialize data and set next to nullptr
    Node(const T& value)
        : data(value), next(nullptr)
    {
    }
};


// ============================================================
// 2. THREAD-SAFE SINGLY LINKED LIST
// ============================================================

template <typename T>
class ThreadSafeList
{
private:

    Node<T>* head;      // Points to the first node
    Node<T>* tail;      // Points to the last node

    mutable mutex mtx;  // Protects shared list data from concurrent access

    condition_variable cv; // Allows consumer threads to wait for elements

    size_t count;       // Tracks the total number of nodes

    bool stopped;       // Indicates whether the list has been shut down


public:

    // ========================================================
    // CONSTRUCTOR
    // ========================================================

    ThreadSafeList()
        : head(nullptr),    // Initially, list has no first node
          tail(nullptr),    // Initially, list has no last node
          count(0),         // Initially, list contains zero elements
          stopped(false)    // List is initially active
    {
    }


    // ========================================================
    // PREVENT COPY CONSTRUCTION AND COPY ASSIGNMENT
    // ========================================================

    // Prevent copying because copying raw pointers would cause
    // two objects to manage the same linked-list nodes.

    ThreadSafeList(const ThreadSafeList&) = delete;

    ThreadSafeList& operator=(const ThreadSafeList&) = delete;


    // ========================================================
    // 3. PUSH_FRONT()
    // Insert a new node at the beginning of the list
    // Time Complexity: O(1)
    // ========================================================

    void push_front(const T& value)
    {
        {
            // Acquire mutex before modifying shared list data
            lock_guard<mutex> lock(mtx);

            // Do not allow insertion after shutdown
            if (stopped)
                return;

            // Create a new node dynamically
            Node<T>* newNode = new Node<T>(value);

            // Connect the new node to the current first node
            newNode->next = head;

            // Make the new node the first node
            head = newNode;

            // If the list was empty, the new node is also the last node
            if (tail == nullptr)
            {
                tail = newNode;
            }

            // Increase the number of nodes
            ++count;
        }

        // Release the mutex before notifying a waiting consumer
        // Wake up one consumer because a new element is available
        cv.notify_one();
    }


    // ========================================================
    // 4. PUSH_BACK()
    // Insert a new node at the end of the list
    // Time Complexity: O(1)
    // ========================================================

    void push_back(const T& value)
    {
        {
            // Acquire mutex before modifying the list
            lock_guard<mutex> lock(mtx);

            // Reject insertion if the list is shut down
            if (stopped)
                return;

            // Create a new node
            Node<T>* newNode = new Node<T>(value);

            // Check whether the list is empty
            if (head == nullptr)
            {
                // First node becomes both head and tail
                head = newNode;
                tail = newNode;
            }
            else
            {
                // Connect the current last node to the new node
                tail->next = newNode;

                // Update tail to point to the new last node
                tail = newNode;
            }

            // Increase node count
            ++count;
        }

        // Notify one waiting consumer that an element is available
        cv.notify_one();
    }


    // ========================================================
    // 5. INSERTNODE()
    // Insert a node at a specific position
    // Position starts from 0
    // Time Complexity: O(n)
    // ========================================================

    bool insertNode(size_t pos, const T& value)
    {
        // Lock mutex because insertion modifies shared data
        lock_guard<mutex> lock(mtx);

        // Reject insertion if:
        // 1. List is shut down
        // 2. Position is greater than the current list size
        if (stopped || pos > count)
            return false;

        // Allocate a new node
        Node<T>* newNode = new Node<T>(value);


        // ----------------------------------------------------
        // CASE 1: Insert at position 0 (beginning)
        // ----------------------------------------------------

        if (pos == 0)
        {
            // Connect new node to the current head
            newNode->next = head;

            // Update head to the new node
            head = newNode;

            // If list was empty, update tail as well
            if (tail == nullptr)
                tail = newNode;
        }

        // ----------------------------------------------------
        // CASE 2: Insert at middle or end
        // ----------------------------------------------------

        else
        {
            // Start traversal from the first node
            Node<T>* current = head;

            // Move to the node immediately before the target position
            for (size_t i = 0; i < pos - 1; ++i)
            {
                current = current->next;
            }

            // Connect new node to the next node
            newNode->next = current->next;

            // Connect previous node to the new node
            current->next = newNode;

            // If new node is the last node, update tail
            if (newNode->next == nullptr)
            {
                tail = newNode;
            }
        }

        // Increase node count after successful insertion
        ++count;

        // Notify one waiting consumer
        cv.notify_one();

        return true;
    }


    // ========================================================
    // 6. POP_FRONT()
    // Remove a node from the beginning
    // Time Complexity: O(1)
    // ========================================================

    bool pop_front(T& result)
    {
        // unique_lock is required because condition_variable::wait()
        // temporarily releases and reacquires the mutex
        unique_lock<mutex> lock(mtx);

        // Wait until either:
        // 1. At least one node becomes available
        // 2. The list is shut down
        //
        // The predicate also handles spurious wakeups.
        cv.wait(lock, [this]()
        {
            return head != nullptr || stopped;
        });

        // If shutdown occurred and no nodes remain, return false
        if (head == nullptr)
            return false;

        // Store the current first node temporarily
        Node<T>* temp = head;

        // Copy the node's value into the caller's variable
        result = temp->data;

        // Move head to the second node
        head = head->next;

        // If the list is now empty, reset tail
        if (head == nullptr)
        {
            tail = nullptr;
        }

        // Delete the old first node to release memory
        delete temp;

        // Decrease node count
        --count;

        return true;
    }


    // ========================================================
    // 7. POP_BACK()
    // Remove a node from the end
    // Time Complexity: O(n)
    // ========================================================

    bool pop_back(T& result)
    {
        // Acquire mutex and allow condition_variable to wait
        unique_lock<mutex> lock(mtx);

        // Wait until data becomes available or shutdown occurs
        cv.wait(lock, [this]()
        {
            return head != nullptr || stopped;
        });

        // If list is empty, there is nothing to remove
        if (head == nullptr)
            return false;

        // Store the last node temporarily
        Node<T>* temp = tail;

        // Copy the last node's value to the output variable
        result = temp->data;


        // ----------------------------------------------------
        // CASE 1: Only one node exists
        // ----------------------------------------------------

        if (head == tail)
        {
            // Delete the only node
            delete temp;

            // Reset both pointers because list is now empty
            head = nullptr;
            tail = nullptr;
        }

        // ----------------------------------------------------
        // CASE 2: Multiple nodes exist
        // ----------------------------------------------------

        else
        {
            // Start traversal from the first node
            Node<T>* current = head;

            // Find the node immediately before the tail
            //
            // In a singly linked list, we cannot directly move
            // backward from tail because there is no prev pointer.
            while (current->next != tail)
            {
                current = current->next;
            }

            // Disconnect the old last node
            current->next = nullptr;

            // Make the previous node the new tail
            tail = current;

            // Delete the old last node
            delete temp;
        }

        // Decrease node count
        --count;

        return true;
    }


    // ========================================================
    // 8. DELETENODE()
    // Delete a node by its value
    // Time Complexity: O(n)
    // ========================================================

    bool deleteNode(const T& value)
    {
        // Lock the list before searching and modifying pointers
        lock_guard<mutex> lock(mtx);

        // Pointer used to traverse the list
        Node<T>* current = head;

        // Stores the node immediately before current
        Node<T>* previous = nullptr;


        // Traverse until:
        // 1. The required value is found
        // 2. The end of the list is reached
        while (current != nullptr && current->data != value)
        {
            previous = current;
            current = current->next;
        }


        // If current is nullptr, the value does not exist
        if (current == nullptr)
            return false;


        // ----------------------------------------------------
        // CASE 1: Deleting the first node
        // ----------------------------------------------------

        if (previous == nullptr)
        {
            // Move head to the second node
            head = current->next;
        }

        // ----------------------------------------------------
        // CASE 2: Deleting a middle or last node
        // ----------------------------------------------------

        else
        {
            // Skip the node being deleted
            previous->next = current->next;
        }


        // If deleting the last node, update tail
        if (current == tail)
        {
            tail = previous;
        }

        // Delete the selected node
        delete current;

        // Decrease node count
        --count;

        return true;
    }


    // ========================================================
    // 9. REVERSELIST()
    // Reverse the singly linked list
    // Time Complexity: O(n)
    // ========================================================

    void reverseList()
    {
        // Protect the list during pointer modifications
        lock_guard<mutex> lock(mtx);

        // Initially, previous points to nullptr
        Node<T>* previous = nullptr;

        // Start traversal from head
        Node<T>* current = head;

        // Temporary pointer to save the next node
        Node<T>* nextNode = nullptr;


        // The old head becomes the new tail after reversal
        tail = head;


        // Traverse the entire linked list
        while (current != nullptr)
        {
            // Save the next node before changing the link
            nextNode = current->next;

            // Reverse the current node's link
            current->next = previous;

            // Move previous one step forward
            previous = current;

            // Move current to the original next node
            current = nextNode;
        }

        // Previous now points to the new first node
        head = previous;
    }


    // ========================================================
    // 10. DISPLAY()
    // Display all nodes
    // Time Complexity: O(n)
    // ========================================================

    void display() const
    {
        // Lock while reading the shared list
        lock_guard<mutex> lock(mtx);

        // Start from the first node
        Node<T>* current = head;

        cout << "List: ";

        // Traverse until the end of the list
        while (current != nullptr)
        {
            // Print current node's value
            cout << current->data << " -> ";

            // Move to the next node
            current = current->next;
        }

        // nullptr indicates the end of the linked list
        cout << "NULL" << endl;
    }


    // ========================================================
    // 11. EMPTY()
    // Check whether the list is empty
    // Time Complexity: O(1)
    // ========================================================

    bool empty() const
    {
        // Lock before reading shared count
        lock_guard<mutex> lock(mtx);

        // Return true if no nodes exist
        return count == 0;
    }


    // ========================================================
    // 12. SIZE()
    // Return the total number of nodes
    // Time Complexity: O(1)
    // ========================================================

    size_t size() const
    {
        // Lock before reading shared count
        lock_guard<mutex> lock(mtx);

        // Return the current number of nodes
        return count;
    }


    // ========================================================
    // 13. SHUTDOWN()
    // Stop further insertions and wake waiting consumers
    // ========================================================

    void shutdown()
    {
        {
            // Lock before changing shutdown state
            lock_guard<mutex> lock(mtx);

            // Mark the list as stopped
            stopped = true;
        }

        // Wake all waiting consumers
        //
        // They will process remaining nodes and then exit
        // when the list becomes empty.
        cv.notify_all();
    }


    // ========================================================
    // 14. DESTRUCTOR
    // Release all dynamically allocated nodes
    // ========================================================

    ~ThreadSafeList()
    {
        // Start deleting from the first node
        Node<T>* current = head;

        // Traverse until all nodes are deleted
        while (current != nullptr)
        {
            // Temporarily save the current node
            Node<T>* temp = current;

            // Move to the next node before deleting current
            current = current->next;

            // Release memory occupied by the current node
            delete temp;
        }

        // Reset pointers after cleanup
        head = nullptr;
        tail = nullptr;
    }
};


// ============================================================
// 15. PRODUCER FUNCTION
// Insert elements into the linked list
// ============================================================

void producer(ThreadSafeList<int>& list)
{
    // Produce values from 1 to 10
    for (int i = 1; i <= 10; ++i)
    {
        // Insert even values at the front
        if (i % 2 == 0)
        {
            cout << "Producer: Inserting at front: "
                 << i << endl;

            list.push_front(i);
        }

        // Insert odd values at the back
        else
        {
            cout << "Producer: Inserting at back: "
                 << i << endl;

            list.push_back(i);
        }

        // Simulate time taken to produce an element
        this_thread::sleep_for(chrono::milliseconds(300));
    }

    cout << "\nProducer: Finished producing." << endl;

    // Inform consumers that no more elements will be produced
    list.shutdown();
}


// ============================================================
// 16. CONSUMER FUNCTION
// Remove elements from the linked list
// ============================================================

void consumer(ThreadSafeList<int>& list)
{
    int value;

    // Initially, remove elements from the front
    bool removeFront = true;

    while (true)
    {
        bool success;

        // Alternate between front and back removal
        if (removeFront)
        {
            // Remove first node
            success = list.pop_front(value);
        }
        else
        {
            // Remove last node
            success = list.pop_back(value);
        }

        // If shutdown occurred and list is empty,
        // pop_front/pop_back returns false and consumer exits
        if (!success)
            break;

        cout << "Consumer: Removed "
             << value
             << endl;

        // Change the next removal operation
        removeFront = !removeFront;

        // Simulate time taken to consume an element
        this_thread::sleep_for(chrono::milliseconds(500));
    }

    cout << "\nConsumer: Finished consuming." << endl;
}


// ============================================================
// 17. MAIN FUNCTION
// ============================================================

int main()
{
    // Create a thread-safe singly linked list
    ThreadSafeList<int> list;


    // --------------------------------------------------------
    // Start producer and consumer threads
    // --------------------------------------------------------

    // Producer inserts elements into the list
    thread producerThread(producer, ref(list));

    // Consumer removes elements from the list
    thread consumerThread(consumer, ref(list));


    // Wait for producer to finish
    producerThread.join();

    // Wait for consumer to finish
    consumerThread.join();


    // Display the remaining number of elements
    cout << "\nFinal list size: "
         << list.size()
         << endl;


    // --------------------------------------------------------
    // Demonstrate individual linked-list operations
    // --------------------------------------------------------

    cout << "\n--- Demonstrating List Operations ---" << endl;

    // Create another list for testing individual operations
    ThreadSafeList<int> demoList;


    // Insert three elements at the end
    demoList.push_back(10);
    demoList.push_back(20);
    demoList.push_back(30);

    // Expected: 10 -> 20 -> 30 -> NULL
    demoList.display();


    // Insert 15 at position 1
    // Expected: 10 -> 15 -> 20 -> 30 -> NULL
    demoList.insertNode(1, 15);

    cout << "After insertion:" << endl;
    demoList.display();


    // Delete the node containing 20
    // Expected: 10 -> 15 -> 30 -> NULL
    demoList.deleteNode(20);

    cout << "After deleting 20:" << endl;
    demoList.display();


    // Reverse the linked list
    // Expected: 30 -> 15 -> 10 -> NULL
    demoList.reverseList();

    cout << "After reversing:" << endl;
    demoList.display();


    int value;


    // Remove the first node
    // Expected removed value: 30
    if (demoList.pop_front(value))
    {
        cout << "Popped from front: " << value << endl;
    }


    // Remove the last node
    // Expected removed value: 10
    if (demoList.pop_back(value))
    {
        cout << "Popped from back: " << value << endl;
    }


    // Display remaining list
    // Expected: 15 -> NULL
    demoList.display();


    // Both lists are automatically destroyed here.
    // Their destructors release any remaining allocated nodes.

    return 0;
}


/*
#include<iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}  
};

class List {
    Node* head;

  public:
    List() : head(nullptr) {}

    // Method to create and insert a node at the end of the list
    void createNode(int val) {
        Node* newNode = new Node(val);
        if (head == nullptr) {
            head = newNode;  // If list is empty, make the new node the head
        } else {
            Node* temp = head;
            while (temp->next != nullptr) {  // Traverse till the last node
                temp = temp->next;
            }
            temp->next = newNode;  // Link the last node to the new node
        }
    }

    // Method to insert a node at a specific position
    void insertNode(int val, int pos) {
        Node* newNode = new Node(val);
        if (pos == 0) {
            // Insert at the beginning
            newNode->next = head;
            head = newNode;
        } else {
            Node* temp = head;
            int index = 0;
            while (temp != nullptr && index < pos - 1) {
                temp = temp->next;
                index++;
            }
            if (temp == nullptr) {
                cout << "Position out of bounds!" << endl;
            } else {
                newNode->next = temp->next;
                temp->next = newNode;
            }
        }
    }

    // Method to reverse the linked list
    void reverseList() {
        Node* prev = nullptr;
        Node* current = head;
        Node* next = nullptr;
        
        while (current != nullptr) {
            next = current->next;  // Store next node
            current->next = prev;  // Reverse the current node's pointer
            prev = current;        // Move prev and current one step forward
            current = next;
        }
        head = prev;  // Update head to the new first element
    }

    // Method to delete a node with a specific value
    void deleteNode(int val) {
        if (head == nullptr) {
            cout << "List is empty!" << endl;
            return;
        }

        // If the node to delete is the head node
        if (head->data == val) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        // Otherwise, find the node to delete
        Node* temp = head;
        while (temp->next != nullptr && temp->next->data != val) {
            temp = temp->next;
        }

        if (temp->next == nullptr) {
            cout << "Value not found!" << endl;
        } else {
            Node* toDelete = temp->next;
            temp->next = temp->next->next;
            delete toDelete;
        }
    }

    // Method to display the list
    void display() const {
        if (head == nullptr) {
            cout << "List is empty!" << endl;
            return;
        }
        Node* temp = head;
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    // Destructor to free memory when the list is no longer needed
    ~List() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
};

int main() {
    List l;

    // Creating nodes and adding to the list
    l.createNode(10);
    l.createNode(20);
    l.createNode(30);
    l.createNode(40);
    l.createNode(50);

    cout << "Original List: ";
    l.display();

    // Inserting a node at position 2
    l.insertNode(25, 2);
    cout << "After inserting 25 at position 2: ";
    l.display();

    // Deleting a node with value 30
    l.deleteNode(30);
    cout << "After deleting 30: ";
    l.display();

    // Reversing the list
    l.reverseList();
    cout << "After reversing the list: ";
    l.display();

    return 0;
}
/*
Original List: 10 20 30 40 50 
After inserting 25 at position 2: 10 20 25 30 40 50 
After deleting 30: 10 20 25 40 50 
After reversing the list: 50 40 25 20 10 
*/




/*
#include <iostream>
using namespace std;
template <typename T>
struct Node {
    T data;
    Node* next;
    Node(T val) : data(val), next(nullptr) {}  
};

template <typename T>
class List {
    Node<T>* head;

  public:
    // Constructor
    List() : head(nullptr) {}

    // Method to create and insert a node at the end of the list
    void createNode(T val) {
        Node<T>* newNode = new Node<T>(val);
        if (head == nullptr) {
            head = newNode;  // If list is empty, make the new node the head
        } else {
            Node<T>* temp = head;
            while (temp->next != nullptr) {  // Traverse till the last node
                temp = temp->next;
            }
            temp->next = newNode;  // Link the last node to the new node
        }
    }

    // Method to insert a node at a specific position
    void insertNode(T val, int pos) {
        Node<T>* newNode = new Node<T>(val);
        if (pos == 0) {
            // Insert at the beginning
            newNode->next = head;
            head = newNode;
        } else {
            Node<T>* temp = head;
            int index = 0;
            while (temp != nullptr && index < pos - 1) {
                temp = temp->next;
                index++;
            }
            if (temp == nullptr) {
                cout << "Position out of bounds!" << endl;
            } else {
                newNode->next = temp->next;
                temp->next = newNode;
            }
        }
    }

    // Method to reverse the linked list
    void reverseList() {
        Node<T>* prev = nullptr;
        Node<T>* current = head;
        Node<T>* next = nullptr;
        
        while (current != nullptr) {
            next = current->next;  // Store next node
            current->next = prev;  // Reverse the current node's pointer
            prev = current;        // Move prev and current one step forward
            current = next;
        }
        head = prev;  // Update head to the new first element
    }

    // Method to delete a node with a specific value
    void deleteNode(T val) {
        if (head == nullptr) {
            cout << "List is empty!" << endl;
            return;
        }

        // If the node to delete is the head node
        if (head->data == val) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        // Otherwise, find the node to delete
        Node<T>* temp = head;
        while (temp->next != nullptr && temp->next->data != val) {
            temp = temp->next;
        }

        if (temp->next == nullptr) {
            cout << "Value not found!" << endl;
        } else {
            Node<T>* toDelete = temp->next;
            temp->next = temp->next->next;
            delete toDelete;
        }
    }

    // Method to display the list
    void display() const {
        if (head == nullptr) {
            cout << "List is empty!" << endl;
            return;
        }
        Node<T>* temp = head;
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    // Destructor to free memory when the list is no longer needed
    ~List() {
        Node<T>* current = head;
        while (current != nullptr) {
            Node<T>* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
};

int main() {
    // Create a generic list for integers
    List<int> intList;

    // Creating nodes and adding to the list
    intList.createNode(10);
    intList.createNode(20);
    intList.createNode(30);
    intList.createNode(40);
    intList.createNode(50);

    cout << "Original List (int): ";
    intList.display();

    // Inserting a node at position 2
    intList.insertNode(25, 2);
    cout << "After inserting 25 at position 2: ";
    intList.display();

    // Deleting a node with value 30
    intList.deleteNode(30);
    cout << "After deleting 30: ";
    intList.display();

    // Reversing the list
    intList.reverseList();
    cout << "After reversing the list: ";
    intList.display();

    // Create a generic list for strings
    List<string> strList;

    // Creating nodes and adding to the list
    strList.createNode("apple");
    strList.createNode("banana");
    strList.createNode("cherry");

    cout << "Original List (string): ";
    strList.display();

    // Inserting a node at position 1
    strList.insertNode("orange", 1);
    cout << "After inserting 'orange' at position 1: ";
    strList.display();

    // Deleting a node with value "banana"
    strList.deleteNode("banana");
    cout << "After deleting 'banana': ";
    strList.display();

    // Reversing the list
    strList.reverseList();
    cout << "After reversing the list: ";
    strList.display();

    return 0;
}
/*
Original List (int): 10 20 30 40 50 
After inserting 25 at position 2: 10 20 25 30 40 50 
After deleting 30: 10 20 25 40 50 
After reversing the list: 50 40 25 20 10 
Original List (string): apple banana cherry 
After inserting 'orange' at position 1: apple orange banana cherry 
After deleting 'banana': apple orange cherry 
After reversing the list: cherry orange apple 
*/