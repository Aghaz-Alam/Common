/*
Important lock types and synchronization mechanisms
These are particularly important for C++ interviews. You should know their declaration, purpose, use cases, and differences.
Mechanism	                Purpose	                                Standard
std::mutex	                Exclusive locking	                    C++11
std::recursive_mutex	    Repeated locking by the owning thread	C++11
std::timed_mutex	        Exclusive locking with timeout	        C++11
std::recursive_timed_mutex	Recursive locking with timeout	        C++11
std::lock_guard	            Simple RAII locking	                    C++11
std::unique_lock	        Flexible RAII locking	                C++11
std::shared_lock	        Shared/read locking	                    C++14
std::shared_mutex	        Shared and exclusive mutex	            C++17
std::scoped_lock	        Lock one or more mutexes using RAII	    C++17
std::condition_variable	    Wait for a condition	                C++11
std::atomic	                Atomic shared operations	            C++11
std::promise / std::future	Transfer results between threads	    C++11
std::async	                Asynchronous task execution	            C++11
std::call_once	            Execute initialization once	            C++11
std::counting_semaphore	    Control access using permits	        C++20
std::latch	                One-time countdown synchronization	    C++20
std::barrier	            Reusable synchronization point	        C++20

Important interview comparison questions
Make sure you can explain these without referring to your notes:
1. std::thread vs std::async.
2. join() vs detach().
3. Race condition vs data race.
4. mutex vs recursive_mutex.
5. lock_guard vs unique_lock.
6. unique_lock vs scoped_lock.
7. lock() vs try_lock().
8. mutex vs shared_mutex.
9. condition_variable::wait() vs wait_for().
10. notify_one() vs notify_all().
11. Mutex vs atomic.
12. promise vs future vs shared_future.
13. Deadlock vs starvation vs livelock.
14. Semaphore vs mutex.
15. Latch vs barrier.
16. memory_order_relaxed vs acquire-release vs sequential consistency.
17. Why must a condition-variable wait use a predicate?
18. Why is a mutex needed even when a condition variable is used?
19. Why is unique_lock required by std::condition_variable::wait()?
20. Why must every joinable thread be joined or detached before its thread object is destroyed?
*/