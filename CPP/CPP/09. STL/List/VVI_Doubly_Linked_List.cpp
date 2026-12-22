
#include <iostream>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <functional>
#include <chrono>
#include <utility>

using namespace std;


// Node structure for a doubly linked list
template <typename T>
struct Node
{
    T data;
    Node<T>* next;
    Node<T>* prev;

    // Initialize node data and set both pointers to nullptr
    Node(const T& value) : data(value), next(nullptr), prev(nullptr) {}
};


template <typename T>
class ThreadSafeList
{
private:

    Node<T>* head;              // Points to the first node
    Node<T>* tail;              // Points to the last node

    mutable mutex mtx;          // Protects shared list data from race conditions
    condition_variable cv;      // Synchronizes producer and consumer threads

    size_t count;               // Maintains the total number of nodes
    bool stopped;               // Indicates whether the list has been shut down


public:

    // Constructor: Initialize an empty list
    // Both head and tail are nullptr, count is zero,
    // and stopped is false
    ThreadSafeList()
        : head(nullptr), tail(nullptr), count(0), stopped(false)
    {
    }


    // --------------------------------------------------
    // Insert element at the FRONT of the list
    // Returns false if the list has been shut down
    // --------------------------------------------------
    bool push_front(const T& value)
    {
        {
            // Acquire mutex to prevent concurrent modifications
            lock_guard<mutex> lock(mtx);

            // Prevent insertion after shutdown
            if (stopped)
                return false;

            // Dynamically allocate a new node
            Node<T>* newNode = new Node<T>(value);

            // If the list is empty, initialize both head and tail
            if (head == nullptr)
            {
                head = tail = newNode;
            }
            else
            {
                // Connect the new node to the current head
                newNode->next = head;

                // Update the previous pointer of the old head
                head->prev = newNode;

                // Make the new node the head
                head = newNode;
            }

            // Increment the total number of nodes
            ++count;
        }

        // Notify one waiting consumer that data is available
        cv.notify_one();

        return true;
    }


    // --------------------------------------------------
    // Insert element at the BACK of the list
    // Returns false if the list has been shut down
    // --------------------------------------------------
    bool push_back(const T& value)
    {
        {
            // Acquire mutex to protect tail and node pointers
            lock_guard<mutex> lock(mtx);

            // Prevent insertion after shutdown
            if (stopped)
                return false;

            // Dynamically allocate a new node
            Node<T>* newNode = new Node<T>(value);

            // If the list is empty, initialize both head and tail
            if (tail == nullptr)
            {
                head = tail = newNode;
            }
            else
            {
                // Connect the new node to the current tail
                newNode->prev = tail;

                // Update the next pointer of the old tail
                tail->next = newNode;

                // Make the new node the tail
                tail = newNode;
            }

            // Increment the total number of nodes
            ++count;
        }

        // Notify one waiting consumer that data is available
        cv.notify_one();

        return true;
    }


    // --------------------------------------------------
    // Insert a node at a specific zero-based position
    // Returns false if position is invalid or list is stopped
    // --------------------------------------------------
    bool insertNode(const T& value, size_t pos)
    {
        {
            // Protect the entire insertion operation
            lock_guard<mutex> lock(mtx);

            // Prevent insertion after shutdown
            if (stopped)
                return false;

            // Validate the requested insertion position
            if (pos > count)
            {
                cout << "Position out of bounds!" << endl;
                return false;
            }

            // Insert at the beginning
            if (pos == 0)
            {
                Node<T>* newNode = new Node<T>(value);

                newNode->next = head;

                if (head != nullptr)
                {
                    head->prev = newNode;
                }
                else
                {
                    tail = newNode;
                }

                head = newNode;
                ++count;
            }

            // Insert at the end
            else if (pos == count)
            {
                Node<T>* newNode = new Node<T>(value);

                newNode->prev = tail;
                tail->next = newNode;
                tail = newNode;

                ++count;
            }

            // Insert somewhere in the middle
            else
            {
                // Start traversal from the head
                Node<T>* current = head;

                // Move to the node at the requested position
                for (size_t i = 0; i < pos; ++i)
                {
                    current = current->next;
                }

                // Allocate the new node
                Node<T>* newNode = new Node<T>(value);

                // Connect the new node between two existing nodes
                newNode->prev = current->prev;
                newNode->next = current;

                // Update neighboring nodes' pointers
                current->prev->next = newNode;
                current->prev = newNode;

                ++count;
            }
        }

        // Notify one waiting consumer that data is available
        cv.notify_one();

        return true;
    }


    // --------------------------------------------------
    // Remove and return the FIRST element (HEAD)
    // Waits if list is empty and producer is still active
    // Returns false when shutdown is complete and list is empty
    // --------------------------------------------------
    bool pop_front(T& result)
    {
        // Acquire an exclusive lock that supports condition-variable waiting
        unique_lock<mutex> lock(mtx);

        // Wait until data becomes available or shutdown occurs
        cv.wait(lock, [this]()
        {
            return head != nullptr || stopped;
        });

        // If list is empty after shutdown, consumer can exit
        if (head == nullptr)
        {
            return false;
        }

        // Store the current head node temporarily
        Node<T>* temp = head;

        // Copy the data before deleting the node
        result = temp->data;

        // Move head to the next node
        head = head->next;

        // If nodes remain, disconnect the previous pointer
        if (head != nullptr)
        {
            head->prev = nullptr;
        }
        else
        {
            // If list becomes empty, reset tail
            tail = nullptr;
        }

        // Release memory occupied by the removed node
        delete temp;

        // Decrement the total number of nodes
        --count;

        // Return true because an element was successfully removed
        return true;
    }


    // --------------------------------------------------
    // Remove and return the LAST element (TAIL)
    // Waits if list is empty and producer is still active
    // Returns false when shutdown is complete and list is empty
    // --------------------------------------------------
    bool pop_back(T& result)
    {
        // Acquire an exclusive lock that supports condition-variable waiting
        unique_lock<mutex> lock(mtx);

        // Wait until data becomes available or shutdown occurs
        cv.wait(lock, [this]()
        {
            return tail != nullptr || stopped;
        });

        // If list is empty after shutdown, consumer can exit
        if (tail == nullptr)
        {
            return false;
        }

        // Store the current tail node temporarily
        Node<T>* temp = tail;

        // Copy the data before deleting the node
        result = temp->data;

        // Move tail to the previous node
        tail = tail->prev;

        // If nodes remain, disconnect the next pointer
        if (tail != nullptr)
        {
            tail->next = nullptr;
        }
        else
        {
            // If list becomes empty, reset head
            head = nullptr;
        }

        // Release memory occupied by the removed node
        delete temp;

        // Decrement the total number of nodes
        --count;

        // Return true because an element was successfully removed
        return true;
    }


    // --------------------------------------------------
    // Search and delete the FIRST node matching the value
    // Returns true if deleted, otherwise false
    // --------------------------------------------------
    bool deleteNode(const T& value)
    {
        // Protect node traversal and deletion from concurrent modifications
        lock_guard<mutex> lock(mtx);

        // Start searching from the head
        Node<T>* temp = head;

        // Traverse until the value is found or the list ends
        while (temp != nullptr && temp->data != value)
        {
            temp = temp->next;
        }

        // Return false if the value does not exist
        if (temp == nullptr)
        {
            return false;
        }

        // If deleting the head, move head to the next node
        if (temp == head)
        {
            head = temp->next;
        }

        // If deleting the tail, move tail to the previous node
        if (temp == tail)
        {
            tail = temp->prev;
        }

        // Connect the previous node to the next node
        if (temp->prev != nullptr)
        {
            temp->prev->next = temp->next;
        }

        // Connect the next node to the previous node
        if (temp->next != nullptr)
        {
            temp->next->prev = temp->prev;
        }

        // Release memory occupied by the deleted node
        delete temp;

        // Decrement the total number of nodes
        --count;

        return true;
    }


    // --------------------------------------------------
    // Reverse the doubly linked list
    // Swap next and prev pointers of every node
    // --------------------------------------------------
    void reverseList()
    {
        // Prevent other threads from accessing the list during reversal
        lock_guard<mutex> lock(mtx);

        // Start traversal from the first node
        Node<T>* current = head;

        // Traverse every node and swap its next and prev pointers
        while (current != nullptr)
        {
            swap(current->next, current->prev);

            // Move to the next node using the swapped pointers
            current = current->prev;
        }

        // Exchange head and tail after reversing all nodes
        swap(head, tail);
    }


    // --------------------------------------------------
    // Display all elements from HEAD to TAIL
    // --------------------------------------------------
    void display() const
    {
        // Prevent concurrent modifications while traversing the list
        lock_guard<mutex> lock(mtx);

        // Start traversal from the head
        Node<T>* temp = head;

        // Handle an empty list
        if (temp == nullptr)
        {
            cout << "List is empty!" << endl;
            return;
        }

        // Traverse and print each node's data
        while (temp != nullptr)
        {
            cout << temp->data << " ";
            temp = temp->next;
        }

        cout << endl;
    }


    // --------------------------------------------------
    // Check whether the list contains any elements
    // --------------------------------------------------
    bool empty() const
    {
        // Acquire mutex to safely read the list state
        lock_guard<mutex> lock(mtx);

        return head == nullptr;
    }


    // --------------------------------------------------
    // Return the total number of nodes in the list
    // --------------------------------------------------
    size_t size() const
    {
        // Acquire mutex to safely read the node count
        lock_guard<mutex> lock(mtx);

        return count;
    }


    // --------------------------------------------------
    // Shutdown the list
    // Prevent further insertions and wake all consumers
    // --------------------------------------------------
    void shutdown()
    {
        {
            // Acquire mutex to update shutdown state safely
            lock_guard<mutex> lock(mtx);

            // Mark the list as stopped
            stopped = true;
        }

        // Wake all waiting consumers so they can check shutdown state
        cv.notify_all();
    }


    // --------------------------------------------------
    // Destructor: Release all dynamically allocated nodes
    // Execute only after all threads have stopped
    // --------------------------------------------------
    ~ThreadSafeList()
    {
        // Start memory cleanup from the head
        Node<T>* current = head;

        while (current != nullptr)
        {
            // Save the next node before deleting the current node
            Node<T>* nextNode = current->next;

            // Release memory occupied by the current node
            delete current;

            // Move to the next node
            current = nextNode;
        }
    }


    // --------------------------------------------------
    // Prevent shallow copying of the linked list
    // Copying raw pointers could cause double deletion
    // and potential memory corruption
    // --------------------------------------------------
    ThreadSafeList(const ThreadSafeList&) = delete;

    ThreadSafeList& operator=(const ThreadSafeList&) = delete;
};


// --------------------------------------------------
// Producer thread: Insert elements into the list
// Even numbers are inserted at the front
// Odd numbers are inserted at the back
// --------------------------------------------------
void producer(ThreadSafeList<int>& lst)
{
    for (int i = 1; i <= 10; i++)
    {
        bool inserted;

        if (i % 2 == 0)
        {
            // Insert even numbers at the front
            inserted = lst.push_front(i);
        }
        else
        {
            // Insert odd numbers at the back
            inserted = lst.push_back(i);
        }

        // Stop producing if insertion is rejected
        if (!inserted)
            break;

        cout << "Producer inserted: " << i << endl;

        // Simulate producer processing time
        this_thread::sleep_for(chrono::milliseconds(100));
    }

    // Notify consumers that no more elements will be produced
    cout << "\nProducer finished. Shutting down list..." << endl;

    lst.shutdown();
}


// --------------------------------------------------
// Consumer thread: Remove elements from the list
// Alternate between removing from front and back
// Exit when shutdown is complete and list is empty
// --------------------------------------------------
void consumer(ThreadSafeList<int>& lst)
{
    int value;
    int iteration = 1;

    // Continue consuming until shutdown is complete and list is empty
    while (true)
    {
        bool removed;

        if (iteration % 2 == 0)
        {
            // Even iterations remove from the back
            removed = lst.pop_back(value);
        }
        else
        {
            // Odd iterations remove from the front
            removed = lst.pop_front(value);
        }

        // Exit if list is shut down and no elements remain
        if (!removed)
            break;

        cout << "Consumer removed: " << value << endl;

        ++iteration;

        // Simulate consumer processing time
        this_thread::sleep_for(chrono::milliseconds(150));
    }

    cout << "\nConsumer exiting. No more elements available." << endl;
}


// --------------------------------------------------
// Main function: Create and coordinate producer
// and consumer threads
// --------------------------------------------------
int main()
{
    // Create an empty thread-safe doubly linked list
    ThreadSafeList<int> lst;

    // Start producer and pass the shared list by reference
    thread producerThread(producer, ref(lst));

    // Start consumer and pass the shared list by reference
    thread consumerThread(consumer, ref(lst));

    // Wait until producer finishes and shuts down the list
    producerThread.join();

    // Wait until consumer processes all remaining elements
    consumerThread.join();

    cout << "\nRemaining elements: " << lst.size() << endl;


    // --------------------------------------------------
    // Demonstrate additional list operations
    // Use a separate list because lst has been shut down
    // --------------------------------------------------

    ThreadSafeList<int> demoList;

    // Insert an element at the back
    demoList.push_back(100);

    // Insert an element at the front
    demoList.push_front(50);

    // Insert 75 at zero-based position 1
    demoList.insertNode(75, 1);

    cout << "\nAfter insertion: ";
    demoList.display();

    // Delete the first node containing value 75
    demoList.deleteNode(75);

    cout << "After deletion: ";
    demoList.display();

    // Reverse the entire linked list
    demoList.reverseList();

    cout << "After reversing: ";
    demoList.display();

    return 0;
}

/*
#include <iostream>
#include <list>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <functional>
#include <chrono>

template <typename T>
class ThreadSafeList
{
  private:
    std::list<T> lst;
    std::mutex mtx;
    std::condition_variable cv;

  public:
    // Insert element at the back
    void push_back(const T& value)
    {
        {
            std::lock_guard<std::mutex> lock(mtx);
            lst.push_back(value);
            std::cout << "Inserted at BACK: " << value << std::endl;
        }

        cv.notify_one();
    }

    // Insert element at the front
    void push_front(const T& value)
    {
        {
            std::lock_guard<std::mutex> lock(mtx);

            lst.push_front(value);
            std::cout << "Inserted at FRONT: " << value << std::endl;
        }
        cv.notify_one();
    }


    // Remove element from the front
    T pop_front()
    {
        std::unique_lock<std::mutex> lock(mtx);

        cv.wait(lock, [this]()
        {
            return !lst.empty();
        });

        T value = lst.front();
        lst.pop_front();
        return value;
    }


    // Remove element from the back
    T pop_back()
    {
        std::unique_lock<std::mutex> lock(mtx);

        cv.wait(lock, [this]()
        {
            return !lst.empty();
        });

        T value = lst.back();
        lst.pop_back();
        return value;
    }


    // Check whether list is empty
    bool empty()
    {
        std::lock_guard<std::mutex> lock(mtx);
        return lst.empty();
    }


    // Return list size
    size_t size()
    {
        std::lock_guard<std::mutex> lock(mtx);
        return lst.size();
    }
};


// Producer thread
void producer(ThreadSafeList<int>& lst)
{
    for (int i = 1; i <= 10; i++)
    {
        if (i % 2 == 0)
        {
            lst.push_front(i);
        }
        else
        {
            lst.push_back(i);
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}


// Consumer thread
void consumer(ThreadSafeList<int>& lst)
{
    for (int i = 1; i <= 10; i++)
    {
        int value;
        if (i % 2 == 0)
        {
            value = lst.pop_back();
        }
        else
        {
            value = lst.pop_front();
        }

        std::cout << "Consumer: Removed value: " << value << std::endl;

        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
}


int main()
{
    ThreadSafeList<int> lst;
    std::thread producerThread(producer, std::ref(lst));
    std::thread consumerThread(consumer, std::ref(lst));

    producerThread.join();
    consumerThread.join();

    std::cout << "\nRemaining elements: " << lst.size() << std::endl;

    return 0;
}
*/
