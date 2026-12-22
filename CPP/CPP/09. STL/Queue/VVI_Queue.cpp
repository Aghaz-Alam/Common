// Thread-Safe Singly Linked Queue

#include <iostream>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <functional>
#include <chrono>
#include <cstddef>

using namespace std;


// ==================================================
// NODE STRUCTURE
// ==================================================

template <typename T>
struct Node
{
    T data;
    Node<T>* next;

    // Initialize node data and next pointer
    Node(const T& value) : data(value), next(nullptr) {}
};


// ==================================================
// THREAD-SAFE QUEUE
// ==================================================

template <typename T>
class ThreadSafeQueue
{
private:

    Node<T>* head;                  // Points to the front of the queue
    Node<T>* tail;                  // Points to the rear of the queue

    mutable mutex mtx;              // Protects shared queue data

    condition_variable cv;          // Synchronizes producer and consumer

    size_t count;                   // Maintains total number of elements

    bool stopped;                   // Indicates whether queue is shut down


public:

    // --------------------------------------------------
    // CONSTRUCTOR
    // --------------------------------------------------

    ThreadSafeQueue(): head(nullptr), tail(nullptr), count(0), stopped(false){}

    // --------------------------------------------------
    // ENQUEUE: Insert an element at the REAR
    // --------------------------------------------------
    bool enqueue(const T& value)
    {
        {
            // Acquire mutex to protect queue modifications
            lock_guard<mutex> lock(mtx);

            // Reject new elements if queue is shut down
            if (stopped)
            {
                return false;
            }

            // Dynamically allocate a new node
            Node<T>* newNode = new Node<T>(value);

            // Check whether the queue is empty
            if (head == nullptr)
            {
                // First node becomes both head and tail
                head = tail = newNode;
            }
            else
            {
                // Connect current rear node to the new node
                tail->next = newNode;

                // Update tail to point to the new rear node
                tail = newNode;
            }

            // Increment the total number of elements
            ++count;
        }

        // Notify one waiting consumer that data is available
        cv.notify_one();

        return true;
    }


    // --------------------------------------------------
    // DEQUEUE: Remove an element from the FRONT
    // Blocks when queue is empty
    // Returns false when shutdown and queue is empty
    // --------------------------------------------------

    bool dequeue(T& result)
    {
        // Acquire exclusive lock
        unique_lock<mutex> lock(mtx);

        // Wait until data becomes available or shutdown occurs
        cv.wait(lock, [this]()
        {
            return head != nullptr || stopped;
        });

        // If queue is empty, no more elements will arrive
        if (head == nullptr)
        {
            return false;
        }

        // Store the current front node temporarily
        Node<T>* temp = head;

        // Copy the front node's data into the output variable
        // Do this before modifying the queue
        result = temp->data;

        // Move head to the next node
        head = head->next;

        // If queue becomes empty, reset tail as well
        if (head == nullptr)
        {
            tail = nullptr;
        }

        // Release memory occupied by the removed node
        delete temp;

        // Decrement the total number of elements
        --count;

        return true;
    }


    // --------------------------------------------------
    // SHUTDOWN: Stop accepting new elements
    // --------------------------------------------------

    void shutdown()
    {
        {
            // Acquire mutex to update queue state safely
            lock_guard<mutex> lock(mtx);

            // Mark queue as stopped
            stopped = true;
        }

        // Wake up all waiting consumers
        cv.notify_all();
    }


    // --------------------------------------------------
    // CHECK WHETHER QUEUE IS EMPTY
    // --------------------------------------------------

    bool empty() const
    {
        // Protect queue state while checking
        lock_guard<mutex> lock(mtx);

        return head == nullptr;
    }


    // --------------------------------------------------
    // RETURN TOTAL NUMBER OF ELEMENTS
    // --------------------------------------------------

    size_t size() const
    {
        // Protect count while reading
        lock_guard<mutex> lock(mtx);

        return count;
    }


    // --------------------------------------------------
    // CHECK WHETHER QUEUE IS SHUT DOWN
    // --------------------------------------------------

    bool isShutdown() const
    {
        lock_guard<mutex> lock(mtx);

        return stopped;
    }


    // --------------------------------------------------
    // DISPLAY ALL ELEMENTS FROM FRONT TO REAR
    // --------------------------------------------------

    void display() const
    {
        // Prevent concurrent modifications during traversal
        lock_guard<mutex> lock(mtx);

        // Start traversal from the front
        Node<T>* current = head;

        // Handle an empty queue
        if (current == nullptr)
        {
            cout << "Queue is empty!" << endl;
            return;
        }

        // Traverse and display every node
        while (current != nullptr)
        {
            cout << current->data << " ";

            // Move to the next node
            current = current->next;
        }

        cout << endl;
    }


    // --------------------------------------------------
    // DESTRUCTOR: RELEASE ALL DYNAMICALLY ALLOCATED NODES
    // --------------------------------------------------

    ~ThreadSafeQueue()
    {
        // Start cleanup from the front
        Node<T>* current = head;

        while (current != nullptr)
        {
            // Save the next node before deleting current
            Node<T>* nextNode = current->next;

            // Release memory occupied by current node
            delete current;

            // Move to the next node
            current = nextNode;
        }

        // Reset queue pointers and count
        head = nullptr;
        tail = nullptr;
        count = 0;
    }


    // --------------------------------------------------
    // PREVENT SHALLOW COPYING
    // --------------------------------------------------
    ThreadSafeQueue(const ThreadSafeQueue&) = delete;
    ThreadSafeQueue& operator=(const ThreadSafeQueue&) = delete;
};


// ==================================================
// PRODUCER THREAD
// ==================================================

void producer(ThreadSafeQueue<int>& q)
{
    for (int i = 1; i <= 10; ++i)
    {
        // Insert an element at the rear of the queue
        if (!q.enqueue(i))
        {
            cout << "Producer: Queue is shut down.\n";
            return;
        }

        cout << "Producer inserted: " << i << endl;

        // Simulate producer processing time
        this_thread::sleep_for(chrono::milliseconds(100));
    }

    cout << "Producer completed.\n";
}


// ==================================================
// CONSUMER THREAD
// ==================================================

void consumer(ThreadSafeQueue<int>& q)
{
    int value;

    // Continue consuming until shutdown and queue is empty
    while (q.dequeue(value))
    {
        cout << "Consumer removed: " << value << endl;

        // Simulate consumer processing time
        this_thread::sleep_for(chrono::milliseconds(150));
    }

    cout << "Consumer stopped. No more elements available.\n";
}


// ==================================================
// MAIN FUNCTION
// ==================================================

int main()
{
    // Create an empty thread-safe queue
    ThreadSafeQueue<int> q;

    // Start producer thread
    thread producerThread(producer, ref(q));

    // Start consumer thread
    thread consumerThread(consumer, ref(q));

    // Wait until producer finishes inserting elements
    producerThread.join();

    // Producer has finished, so initiate queue shutdown
    q.shutdown();

    cout << "\nQueue shutdown initiated.\n";

    // Wait until consumer processes all remaining elements
    consumerThread.join();

    // Display final queue status
    cout << "\nRemaining elements: " << q.size() << endl;

    cout << "Queue contents: ";
    q.display();

    cout << "Queue shutdown status: " << (q.isShutdown() ? "Yes" : "No") << endl;

    return 0;
}