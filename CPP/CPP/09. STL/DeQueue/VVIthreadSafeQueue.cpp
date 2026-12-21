//Thread safe
#include <iostream>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <functional>
#include <chrono>

using namespace std;


// Node structure for a singly linked list
template <typename T>
struct Node
{
    T data;
    Node<T>* next;

    // Initialize node data and set next pointer to nullptr
    Node(const T& value) : data(value), next(nullptr) {}
};


template <typename T>
class ThreadSafeQueue
{
private:

    Node<T>* head;                  // Points to the first node
    Node<T>* tail;                  // Points to the last node

    mutable mutex mtx;              // Protects shared queue data

    condition_variable cv;          // Synchronizes producer and consumer threads

    size_t count;                   // Maintains the total number of nodes

    bool stopped;                   // Indicates whether the queue is shut down


public:

    // Constructor: Initialize an empty queue
    // Both head and tail are nullptr, count is zero,
    // and stopped is false
    ThreadSafeQueue()
        : head(nullptr), tail(nullptr), count(0), stopped(false)
    {
    }


    // --------------------------------------------------
    // Insert element at the FRONT of the queue
    // Returns false if the queue has been shut down
    // --------------------------------------------------
    bool push_front(const T& value)
    {
        {
            // Acquire mutex to prevent concurrent modifications
            lock_guard<mutex> lock(mtx);

            // Do not allow insertion after shutdown
            if (stopped)
                return false;

            // Dynamically allocate a new node
            Node<T>* newNode = new Node<T>(value);

            // Connect the new node to the current head
            newNode->next = head;

            // Make the new node the head
            head = newNode;

            // If queue was empty, new node is also the tail
            if (tail == nullptr)
            {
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
    // Insert element at the BACK of the queue
    // Returns false if the queue has been shut down
    // --------------------------------------------------
    bool push_back(const T& value)
    {
        {
            // Acquire mutex to protect queue pointers
            lock_guard<mutex> lock(mtx);

            // Do not allow insertion after shutdown
            if (stopped)
                return false;

            // Dynamically allocate a new node
            Node<T>* newNode = new Node<T>(value);

            // If queue is empty, initialize head and tail
            if (tail == nullptr)
            {
                head = tail = newNode;
            }
            else
            {
                // Connect the current tail to the new node
                tail->next = newNode;

                // Update tail to point to the new last node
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
    // Returns false if position is invalid or queue is stopped
    // --------------------------------------------------
    bool insertAt(const T& value, size_t pos)
    {
        bool inserted = false;

        {
            // Protect the entire insertion operation
            lock_guard<mutex> lock(mtx);

            // Do not allow insertion after shutdown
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
                head = newNode;

                // If queue was empty, update tail as well
                if (tail == nullptr)
                {
                    tail = newNode;
                }

                ++count;
                inserted = true;
            }

            // Insert at the end
            else if (pos == count)
            {
                Node<T>* newNode = new Node<T>(value);

                tail->next = newNode;
                tail = newNode;

                ++count;
                inserted = true;
            }

            // Insert somewhere in the middle
            else
            {
                // Start traversal from the head
                Node<T>* current = head;

                // Move to the node immediately before target position
                for (size_t i = 0; i < pos - 1; ++i)
                {
                    current = current->next;
                }

                // Allocate the new node
                Node<T>* newNode = new Node<T>(value);

                // Connect new node to the next node
                newNode->next = current->next;

                // Connect previous node to new node
                current->next = newNode;

                ++count;
                inserted = true;
            }
        }

        // Notify a waiting consumer if insertion succeeded
        if (inserted)
            cv.notify_one();

        return inserted;
    }


    // --------------------------------------------------
    // Remove and return the FIRST element (HEAD)
    // Waits if queue is empty and producer is still active
    // Returns false when shutdown is complete and queue is empty
    // --------------------------------------------------
    bool pop_front(T& result)
    {
        // Acquire an exclusive lock that supports condition-variable waiting
        unique_lock<mutex> lock(mtx);

        // Wait until data becomes available or queue is shut down
        cv.wait(lock, [this]()
        {
            return head != nullptr || stopped;
        });

        // If queue is empty after shutdown, consumer can exit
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

        // If queue becomes empty, reset tail
        if (head == nullptr)
        {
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
    // Waits if queue is empty and producer is still active
    // Returns false when shutdown is complete and queue is empty
    // --------------------------------------------------
    bool pop_back(T& result)
    {
        // Acquire an exclusive lock that supports condition-variable waiting
        unique_lock<mutex> lock(mtx);

        // Wait until data becomes available or queue is shut down
        cv.wait(lock, [this]()
        {
            return head != nullptr || stopped;
        });

        // If queue is empty after shutdown, consumer can exit
        if (head == nullptr)
        {
            return false;
        }

        // Store the current tail node temporarily
        Node<T>* temp = tail;

        // Copy the data before deleting the node
        result = temp->data;

        // If only one node exists, reset both head and tail
        if (head == tail)
        {
            head = tail = nullptr;
        }
        else
        {
            // Start traversal from the head
            Node<T>* current = head;

            // Find the node immediately before the tail
            while (current->next != tail)
            {
                current = current->next;
            }

            // Remove the link to the last node
            current->next = nullptr;

            // Update tail to the previous node
            tail = current;
        }

        // Release memory occupied by the removed node
        delete temp;

        // Decrement the total number of nodes
        --count;

        // Return true because an element was successfully removed
        return true;
    }


    // --------------------------------------------------
    // Delete a node at a specific zero-based position
    // Returns true if deleted, otherwise false
    // --------------------------------------------------
    bool deleteAt(size_t pos)
    {
        // Protect node traversal and deletion
        lock_guard<mutex> lock(mtx);

        // Validate the requested position
        if (pos >= count)
        {
            cout << "Position out of bounds!" << endl;
            return false;
        }

        // Store the node to be deleted
        Node<T>* temp = head;

        // Delete the first node
        if (pos == 0)
        {
            // Move head to the next node
            head = head->next;

            // If queue becomes empty, reset tail
            if (head == nullptr)
            {
                tail = nullptr;
            }
        }
        else
        {
            // Start traversal from the head
            Node<T>* current = head;

            // Find the node immediately before target position
            for (size_t i = 0; i < pos - 1; ++i)
            {
                current = current->next;
            }

            // Store the target node
            temp = current->next;

            // Skip the target node
            current->next = temp->next;

            // If deleting the last node, update tail
            if (temp == tail)
            {
                tail = current;
            }
        }

        // Release memory occupied by the deleted node
        delete temp;

        // Decrement the total number of nodes
        --count;

        return true;
    }


    // --------------------------------------------------
    // Check whether queue is empty
    // --------------------------------------------------
    bool empty() const
    {
        // Acquire mutex to safely read queue state
        lock_guard<mutex> lock(mtx);

        return head == nullptr;
    }


    // --------------------------------------------------
    // Return the total number of nodes
    // --------------------------------------------------
    size_t size() const
    {
        // Acquire mutex to safely read node count
        lock_guard<mutex> lock(mtx);

        return count;
    }


    // --------------------------------------------------
    // Shutdown the queue
    // Prevent further insertions and wake all consumers
    // If the producer finishes early and the queue becomes empty, 
    // the consumer waits indefinitely because it doesn't know that the producer 
    // has finished.
    // --------------------------------------------------
    void shutdown()
    {
        {
            // Acquire mutex to update shutdown state safely
            lock_guard<mutex> lock(mtx);

            // Mark the queue as stopped
            stopped = true;
        }

        // Wake all waiting consumers so they can check shutdown state
        cv.notify_all();
    }


    // --------------------------------------------------
    // Display all elements from HEAD to TAIL
    // --------------------------------------------------
    void display() const
    {
        // Prevent concurrent modifications during traversal
        lock_guard<mutex> lock(mtx);

        // Start traversal from the head
        Node<T>* current = head;

        // Handle an empty queue
        if (current == nullptr)
        {
            cout << "Queue is empty!" << endl;
            return;
        }

        // Traverse and print every node
        while (current != nullptr)
        {
            cout << current->data << " ";
            current = current->next;
        }

        cout << endl;
    }


    // --------------------------------------------------
    // Destructor: Release all dynamically allocated nodes
    // Must execute only after all threads have stopped
    // --------------------------------------------------
    ~ThreadSafeQueue()
    {
        // Start memory cleanup from the head
        Node<T>* current = head;

        while (current != nullptr)
        {
            // Save next node before deleting current node
            Node<T>* nextNode = current->next;

            // Release memory occupied by current node
            delete current;

            // Move to the next node
            current = nextNode;
        }
    }


    // --------------------------------------------------
    // Prevent shallow copying of the queue
    // Copying raw pointers could cause double deletion
    // and potential memory corruption
    // --------------------------------------------------
    ThreadSafeQueue(const ThreadSafeQueue&) = delete;
    ThreadSafeQueue& operator=(const ThreadSafeQueue&) = delete;
};


// --------------------------------------------------
// Producer thread: Insert elements into the queue
// --------------------------------------------------
void producer(ThreadSafeQueue<int>& q)
{
    for (int i = 1; i <= 10; i++)
    {
        // Insert element at the back of the queue
        if (!q.push_back(i))
        {
            break;
        }

        cout << "Producer inserted: " << i << endl;

        // Simulate producer processing time
        this_thread::sleep_for(chrono::milliseconds(100));
    }

    // Notify consumers that no more elements will be produced
    cout << "\nProducer finished. Shutting down queue..." << endl;

    q.shutdown();
}


// --------------------------------------------------
// Consumer thread: Remove elements from the queue
// --------------------------------------------------
void consumer(ThreadSafeQueue<int>& q)
{
    int value;

    // Continue consuming until shutdown is complete and queue is empty
    while (q.pop_front(value))
    {
        cout << "Consumer removed: " << value << endl;

        // Simulate consumer processing time
        this_thread::sleep_for(chrono::milliseconds(150));
    }

    cout << "\nConsumer exiting. No more elements available." << endl;
}


// --------------------------------------------------
// Main function: Create and coordinate threads
// --------------------------------------------------
int main()
{
    // Create an empty thread-safe queue
    ThreadSafeQueue<int> q;

    // Start producer and pass the shared queue by reference
    thread producerThread(producer, ref(q));

    // Start consumer and pass the shared queue by reference
    thread consumerThread(consumer, ref(q));

    // Wait until producer finishes and shuts down the queue
    producerThread.join();

    // Wait until consumer finishes processing remaining elements
    consumerThread.join();

    cout << "\nRemaining elements: " << q.size() << endl;


    // --------------------------------------------------
    // Demonstrate additional queue operations
    // Use a separate queue because q has been shut down
    // --------------------------------------------------

    ThreadSafeQueue<int> demoQueue;

    // Insert element at the front
    demoQueue.push_front(100);

    // Insert element at the back
    demoQueue.push_back(200);

    // Insert 150 at zero-based position 1
    demoQueue.insertAt(150, 1);

    cout << "\nAfter insertion: ";
    demoQueue.display();

    // Remove and return the first element
    int value;

    if (demoQueue.pop_front(value))
        cout << "Removed front: " << value << endl;

    // Remove and return the last element
    if (demoQueue.pop_back(value))
        cout << "Removed back: " << value << endl;

    // Insert elements for positional deletion
    demoQueue.push_back(300);
    demoQueue.push_back(400);
    demoQueue.push_back(500);

    cout << "\nBefore positional deletion: ";
    demoQueue.display();

    // Delete the node at zero-based position 1
    demoQueue.deleteAt(1);

    cout << "After positional deletion: ";
    demoQueue.display();

    return 0;
}
/*
| Operation | Purpose | Time complexity |
|---|---|---:|
| `push_front()` | Insert at beginning | O(1) |
| `push_back()` | Insert at end | O(1) |
| `insertAt()` | Insert at specified position | O(n) |
| `pop_front()` | Remove from beginning | O(1) |
| `pop_back()` | Remove from end | O(n) |
| `deleteAt()` | Delete at specified position | O(n) |
| `empty()` | Check whether empty | O(1) |
| `size()` | Return node count | O(1) |
| `display()` | Print all elements | O(n) |
*/































/*
#include <iostream>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <functional>
#include <chrono>

using namespace std;

// Node structure
template <typename T>
struct Node
{
    T data;
    Node<T>* next;

    Node(const T& value):data(value), next(nullptr){}
};

template <typename T>
class ThreadSafeQueue
{
  private:
    Node<T>* head;
    Node<T>* tail;

    mutex mtx;
    condition_variable cv;
    size_t count;

  public:
    // Constructor
    ThreadSafeQueue():head(nullptr), tail(nullptr), count(0){}

    // Insert element at the rear
    void push(const T& value)
    {
        {
            lock_guard<mutex> lock(mtx);
            Node<T>* newNode = new Node<T>(value);

            if (tail == nullptr)
            {
                head = tail = newNode;
            }
            else
            {
                tail->next = newNode;
                tail = newNode;
            }
            ++count;
            cout << "Producer inserted: " << value << endl;
        }
        cv.notify_one();
    }

    // Remove element from the front
    T pop()
    {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [this]()
        {
            return head != nullptr;
        });

        Node<T>* temp = head;
        T value = temp->data;
        head = head->next;

        if (head == nullptr)
        {
            tail = nullptr;
        }
        delete temp;
        --count;
        return value;
    }


    // Check whether queue is empty
    bool empty()
    {
        lock_guard<mutex> lock(mtx);
        return head == nullptr;
    }

    // Return queue size
    size_t size()
    {
        lock_guard<mutex> lock(mtx);
        return count;
    }

    // Destructor
    ~ThreadSafeQueue()
    {
        Node<T>* current = head;
        while (current != nullptr)
        {
            Node<T>* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    // Prevent shallow copying
    ThreadSafeQueue(const ThreadSafeQueue&) = delete;
    ThreadSafeQueue& operator=(const ThreadSafeQueue&) = delete;
};

// Producer thread
void producer(ThreadSafeQueue<int>& q)
{
    for (int i = 1; i <= 10; i++)
    {
        q.push(i);
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}

// Consumer thread
void consumer(ThreadSafeQueue<int>& q)
{
    for (int i = 1; i <= 10; i++)
    {
        int value = q.pop();
        cout << "Consumer removed: " << value << endl;
        this_thread::sleep_for(chrono::milliseconds(150));
    }
}

int main()
{
    ThreadSafeQueue<int> q;
    thread producerThread(producer, ref(q));
    thread consumerThread(consumer, ref(q));

    producerThread.join();
    consumerThread.join();

    cout << "\nRemaining elements: "<< q.size() << endl;

    return 0;
}
*/







/*
#include <iostream>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>

template <typename T>
class ThreadSafeQueue
{
   private:
     std::queue<T> q;
     std::mutex mtx;
     std::condition_variable cv;
   public:
    // Insert an element into the queue
     void push(const T& value)
     {
      
        {
            std::lock_guard<std::mutex> lock(mtx);
            q.push(value);
        }

        // Notify one waiting consumer
        cv.notify_one();
    }

    // Remove an element from the queue
    T pop()
    {
        std::unique_lock<std::mutex> lock(mtx);

        // Wait until queue contains data
        cv.wait(lock, [this]()
        {
            return !q.empty();
        });

        T value = q.front();
        q.pop();
        return value;
    }

    // Check whether queue is empty
    bool empty()
    {
        std::lock_guard<std::mutex> lock(mtx);
        return q.empty();
    }
};
// Producer function
void producer(ThreadSafeQueue<int>& q)
{
    for (int i = 1; i <= 5; i++)
    {
        std::cout << "Producer: " << i << std::endl;

        q.push(i);
    }
}
// Consumer function
void consumer(ThreadSafeQueue<int>& q)
{
    for (int i = 1; i <= 5; i++)
    {
        int value = q.pop();
        std::cout << "Consumer received: " << value << std::endl;
    }
}
int main()
{
    ThreadSafeQueue<int> q;
    std::thread t1(producer, std::ref(q));
    std::thread t2(consumer, std::ref(q));

    t1.join();
    t2.join();

    return 0;
}
*/


/*
#include <iostream>
#include <deque>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <functional>

template <typename T>
class ThreadSafeDeque
{
  private:
    std::deque<T> dq;
    std::mutex mtx;
    std::condition_variable cv;

   public:
    // Insert element at the back
    void push_back(const T& value)
    {
        {
            std::lock_guard<std::mutex> lock(mtx);
            dq.push_back(value);
            std::cout << "Inserted at BACK: "<< value << std::endl;
        }

        cv.notify_one();
    }

    // Insert element at the front
    void push_front(const T& value)
    {
        {
            std::lock_guard<std::mutex> lock(mtx);
            dq.push_front(value);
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
            return !dq.empty();
        });

        T value = dq.front();

        dq.pop_front();

        return value;
    }

    // Remove element from the back
    T pop_back()
    {
        std::unique_lock<std::mutex> lock(mtx);

        cv.wait(lock, [this]()
        {
            return !dq.empty();
        });

        T value = dq.back();

        dq.pop_back();

        return value;
    }

    // Check whether deque is empty
    bool empty()
    {
        std::lock_guard<std::mutex> lock(mtx);

        return dq.empty();
    }

    // Return deque size
    size_t size()
    {
        std::lock_guard<std::mutex> lock(mtx);

        return dq.size();
    }
};


// Producer thread
void producer(ThreadSafeDeque<int>& q)
{
    for (int i = 1; i <= 10; i++)
    {
        if (i % 2 == 0)
        {
            q.push_front(i);
        }
        else
        {
            q.push_back(i);
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}


// Consumer thread
void consumer(ThreadSafeDeque<int>& q)
{
     for (int i = 1; i <= 10; i++)
    {
        int value;

        if (i % 2 == 0)
        {
            value = q.pop_back();
        }
        else
        {
            value = q.pop_front();
        }

        std::cout << "Consumer: Removed value: "<< value << std::endl;

        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
}


int main()
{
    ThreadSafeDeque<int> q;
    std::thread producerThread(producer, std::ref(q));
    std::thread consumerThread(consumer, std::ref(q));

    producerThread.join();
    consumerThread.join();

    std::cout << "\nRemaining elements: " << q.size() << std::endl;

    return 0;
}
*/