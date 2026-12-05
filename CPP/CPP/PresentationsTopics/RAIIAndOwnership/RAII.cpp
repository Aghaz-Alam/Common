
Topic 1: RAII and Ownership
1.1 Resource management problem
A resource is something acquired and later released: heap memory, file handles, mutex locks, sockets, database sessions, GPIO/I2C/SPI handles, or vendor device handles. 
Resource leaks are not limited to memory; a forgotten mutex unlock can deadlock threads, and a leaked socket can exhaust file descriptors.
void process()
{
    int* ptr = new int(100); // heap allocation
    // use *ptr
    delete ptr;              // release
}
Manual cleanup is fragile. An early return, exception, or future code change can bypass delete. A raw pointer stores an address; it does not automatically delete the object it points to.
1.2 Exception path and stack unwinding
#include <iostream>
#include <stdexcept>
 
void process()
{
    int* ptr = new int(100);
    std::cout << "Value = " << *ptr << '\\n';
    throw std::runtime_error("processing failed");
    delete ptr; // never reached
}
 
int main()
{
    try { process(); }
    catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << '\\n';
    }
}
Expected output:
Value = 100
Caught: processing failed
The exception transfers control to the matching handler. C++ performs stack unwinding: automatic objects in exited scopes are destroyed in reverse construction order. But ptr is only a pointer variable. Destroying the pointer variable does not delete the separately allocated int. The allocation remains leaked while the process continues.
Trainer distinction: the pointer variable and the dynamically allocated object have different lifetimes and usually occupy different storage.
1.3 RAII — Resource Acquisition Is Initialization
RAII is a C++ technique in which an object acquires a resource during construction and releases it in its destructor. The resource lifetime is tied to the owner's object lifetime.
    • Constructor establishes a valid resource-owning state.
    • Methods use the resource through a controlled interface.
    • Destructor releases the resource when the owner is destroyed.
    • Automatic objects are destroyed on normal scope exit, early return and exception unwinding.
Analogy: reserve a meeting room, conduct the meeting, and leave. A room-guard object owns the reservation and releases it when the guard leaves scope. Callers do not need to remember a separate cleanup command.
1.4 Complete RAII class: owning an integer
#include <iostream>
#include <stdexcept>
 
class IntOwner {
    int* ptr;
public:
    explicit IntOwner(int value) : ptr(new int(value)) {
        std::cout << "Resource acquired\\n";
    }
    ~IntOwner() {
        delete ptr;
        std::cout << "Resource released\\n";
    }
    int value() const { return *ptr; }
 
    IntOwner(const IntOwner&) = delete;
    IntOwner& operator=(const IntOwner&) = delete;
};
 
void work()
{
    IntOwner data(100);
    std::cout << "Value = " << data.value() << '\\n';
    throw std::runtime_error("failure in work");
}
 
int main()
{
    try { work(); }
    catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << '\\n';
    }
}
Expected output:
Resource acquired
Value = 100
Resource released
Caught: failure in work
The destructor runs before the catch handler because work()'s local object is destroyed during stack unwinding. Copy operations are deleted so two objects cannot accidentally own the same raw pointer and both delete it. This is a teaching class; production code should normally use standard RAII types such as unique_ptr, string and vector.
1.5 Owning vs borrowed references
Relationship
Meaning
Typical form
Rule
Owning
Responsible for lifetime/release
unique_ptr, shared_ptr, RAII wrapper
Owner controls when resource is released
Borrowed
Can access but must not destroy
T&, T*, string_view
Must not outlive or outlast validity of owner
Observer
Non-owning handle, often nullable
T* by convention
Document nullability and lifetime

A reference is not automatically safe: it can dangle if the referred object is destroyed. A raw pointer is not automatically non-owning either; ownership is a design contract.
#include <iostream>
#include <memory>
 
void printValue(const int& value) { // borrowed reference
    std::cout << value << '\\n';
}
 
int main()
{
    auto owner = std::make_unique<int>(42); // owns
    printValue(*owner);                     // temporary borrow
    int* observer = owner.get();             // non-owning observer
    std::cout << *observer << '\\n';
    // Do not delete observer: owner owns the int.
}
Output: 42 then 42. get() exposes an address but does not transfer ownership. Deleting that address while owner still owns it would cause double deletion/undefined behaviour.
1.6 RAII for mutexes
A mutex protects shared state. If lock() is called and unlock() is missed, other threads may block indefinitely. lock_guard acquires in its constructor and unlocks in its destructor. unique_lock provides additional flexibility such as deferred locking and unlock/relock.
#include <iostream>
#include <mutex>
 
std::mutex dataMutex;
int sharedValue = 0;
 
void update()
{
    std::lock_guard<std::mutex> lock(dataMutex);
    ++sharedValue;
    std::cout << "Updated value = " << sharedValue << '\\n';
    // An exception here still destroys lock and unlocks the mutex.
}
 
int main() { update(); update(); }
Output: Updated value = 1, then Updated value = 2. This demonstrates lock lifetime; in a real concurrent program, the mutex must outlive all threads using it.
1.7 RAII for sockets and hardware
On Linux/POSIX, a socket is commonly represented by an integer file descriptor. A wrapper owns it, closes it in the destructor, disables copying and supports safe move transfer.
#include <unistd.h>
#include <sys/socket.h>
#include <stdexcept>
#include <utility>
 
class Socket {
    int fd;
public:
    explicit Socket(int domain = AF_INET)
        : fd(::socket(domain, SOCK_STREAM, 0))
    {
        if (fd == -1) throw std::runtime_error("socket creation failed");
    }
    ~Socket() { if (fd != -1) ::close(fd); }
 
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;
 
    Socket(Socket&& other) noexcept : fd(other.fd) {
        other.fd = -1;
    }
    Socket& operator=(Socket&& other) noexcept {
        if (this != &other) {
            if (fd != -1) ::close(fd);
            fd = other.fd;
            other.fd = -1;
        }
        return *this;
    }
    int get() const noexcept { return fd; }
};
This is Linux/POSIX-specific and demonstrates ownership mechanics, not a complete networking client. A moved-from object is set to -1 so its destructor does not close the descriptor transferred to the destination. Hardware wrappers follow the same pattern: constructor acquires a GPIO/I2C/SPI/vendor handle; destructor calls the matching platform release API. The real API depends on libgpiod, vendor SDK or target platform.
1.8 RAII takeaways
    • RAII applies to every resource that needs cleanup, not only heap memory.
    • Destructors should not throw; a throwing destructor during stack unwinding can terminate the program.
    • An owning wrapper must define/disable copying and implement safe move semantics if transfer is supported.
    • Borrowed pointers/references must not outlive their owner.
    • Prefer standard RAII library types before creating custom wrappers.
Ask: what happens if a function returns early while holding a lock_guard? Answer: its destructor runs and unlocks the mutex.

PART 2 — SMART POINTERS
Timing: 35 minutes. Keep returning to one question: who owns this object, and what event ends its lifetime?
2.1 unique_ptr — exclusive ownership
unique_ptr represents one exclusive owner. It is non-copyable because copying would create two owners; it is movable because moving transfers ownership. When destroyed, reset or reassigned, its deleter releases the managed object.
#include <iostream>
#include <memory>
 
int main()
{
    auto first = std::make_unique<int>(10);
    std::cout << *first << '\\n';
 
    // auto copy = first; // compile-time error: unique_ptr cannot copy
 
    auto second = std::move(first);
    std::cout << std::boolalpha << (first == nullptr) << '\\n';
    std::cout << *second << '\\n';
}
Output: 10, true, 10. After move, first is valid but empty. Do not dereference it until it owns another object. Use unique_ptr by default when there is one clear owner.
2.2 unique_ptr arrays
#include <iostream>
#include <memory>
int main()
{
    auto values = std::make_unique<int[]>(3);
    values[0] = 11; values[1] = 22; values[2] = 33;
    for (int i = 0; i < 3; ++i) std::cout << values[i] << ' ';
}
Output: 11 22 33. The array specialization performs the correct array cleanup. Prefer vector when you need a resizable sequence and container operations.
2.3 shared_ptr — shared ownership
shared_ptr represents shared ownership. Copies share a control block. The object is destroyed when the last strong owner is destroyed, reset or reassigned.
#include <iostream>
#include <memory>
int main()
{
    auto p1 = std::make_shared<int>(50);
    std::cout << p1.use_count() << '\\n';
    {
        auto p2 = p1;
        std::cout << p1.use_count() << '\\n';
        std::cout << *p2 << '\\n';
    }
    std::cout << p1.use_count() << '\\n';
}
Output: 1, 2, 50, 1. Copying increments the strong ownership count; destruction decrements it. use_count() is useful for learning/debugging, but should rarely drive program logic, particularly in multithreaded code. shared_ptr does not make the pointed-to object itself thread-safe.
2.4 Control block
A shared_ptr typically refers to the managed object and a control block. Conceptually, the control block tracks strong and weak ownership counts and stores deleter/allocator state. Exact layout and count representation are implementation-dependent.
    • Strong count: number of shared_ptr owners.
    • Weak count: weak observers plus any implementation bookkeeping.
    • Deleter: cleanup operation for the resource.
    • make_shared commonly combines object and control block in one allocation; constructing shared_ptr from a separately allocated raw pointer commonly uses a separate control-block allocation.
A weak observer does not keep the object alive. The control block may remain after object destruction while weak observers still refer to it.
2.5 weak_ptr — non-owning observer
weak_ptr observes an object managed by shared_ptr without increasing its strong count. lock() safely attempts to obtain temporary shared ownership and returns an empty shared_ptr if the object has expired.
#include <iostream>
#include <memory>
int main()
{
    std::weak_ptr<int> observer;
    {
        auto owner = std::make_shared<int>(77);
        observer = owner;
        std::cout << std::boolalpha << observer.expired() << '\\n';
        if (auto temporary = observer.lock())
            std::cout << *temporary << '\\n';
    }
    std::cout << observer.expired() << '\\n';
    if (auto temporary = observer.lock())
        std::cout << *temporary << '\\n';
    else
        std::cout << "Object no longer exists\\n";
}
Output: false, 77, true, Object no longer exists. Do not check expired() and then assume a later lock() must succeed: another thread may release the final owner between those operations. Test lock() directly.
2.6 shared_ptr cycles
If object A owns B through shared_ptr and B owns A through shared_ptr, both strong counts can remain non-zero after external owners disappear. Neither object is destroyed: a reference cycle causes a leak.
#include <iostream>
#include <memory>
struct Node {
    std::shared_ptr<Node> next;
    ~Node() { std::cout << "Node destroyed\\n"; }
};
int main()
{
    auto a = std::make_shared<Node>();
    auto b = std::make_shared<Node>();
    a->next = b;
    b->next = a;
    std::cout << a.use_count() << ' ' << b.use_count() << '\\n';
}
Output: 2 2; no destructor messages. Fix the non-owning direction with weak_ptr:
#include <iostream>
#include <memory>
struct Node {
    std::weak_ptr<Node> next;
    ~Node() { std::cout << "Node destroyed\\n"; }
};
int main()
{
    auto a = std::make_shared<Node>();
    auto b = std::make_shared<Node>();
    a->next = b;
    b->next = a;
}
Output: Node destroyed twice (order is unspecified). Decide which relationship truly owns and which only observes; weak_ptr is not a universal replacement for shared_ptr.
2.7 Custom deleters
A custom deleter adapts a smart pointer to resources not released by delete: FILE*, file descriptors, sockets, C handles and vendor resources. The deleter must match the acquisition API.
#include <cstdio>
#include <memory>
#include <iostream>
 
struct FileCloser {
    void operator()(std::FILE* f) const {
        if (f) {
            std::fclose(f);
            std::cout << "File closed\\n";
        }
    }
};
 
int main()
{
    std::unique_ptr<std::FILE, FileCloser> file(std::fopen("sample.txt", "w"));
    if (!file) {
        std::cout << "Open failed\\n";
        return 1;
    }
    std::fputs("RAII file example\\n", file.get());
    std::cout << "Writing complete\\n";
}
If opening succeeds, output is Writing complete then File closed. unique_ptr's deleter type forms part of its type. A lambda deleter is also possible. Never use delete for a resource that requires fclose/close/vendor_release.
2.8 make_unique and make_shared
Factory
Standard
Use
make_unique<T>(args...)
C++14
Create T and return unique_ptr<T>
make_shared<T>(args...)
C++11
Create T and return shared_ptr<T>

Factories reduce explicit new, express intent and help exception safety. make_shared commonly combines object and control block in one allocation. Trade-off: the combined allocation may remain reserved until weak observers are gone, even after the managed object has been destroyed.
#include <iostream>
#include <memory>
#include <string>
struct Device {
    explicit Device(std::string n) : name(std::move(n)) {
        std::cout << "Created " << name << '\\n';
    }
    ~Device() { std::cout << "Destroyed " << name << '\\n'; }
    std::string name;
};
int main()
{
    auto exclusive = std::make_unique<Device>("Sensor");
    auto shared = std::make_shared<Device>("Camera");
}
Output: Created Sensor; Created Camera; Destroyed Camera; Destroyed Sensor. Locals are destroyed in reverse construction order.
2.9 Selection guide and traps
Requirement
Choice
Reason
One clear owner
unique_ptr
Exclusive, movable ownership
Several genuine owners
shared_ptr
Lifetime ends after final owner
Observe shared object without extending lifetime
weak_ptr
Non-owning observation and cycle breaking
Temporary borrow
T* or T&
No ownership transfer; lifetime contract required
C API resource
Smart pointer + custom deleter
Calls correct release function

Never create two independent shared_ptr objects from the same raw pointer. They create separate control blocks and can double-delete:
int* raw = new int(9);
std::shared_ptr<int> a(raw);
std::shared_ptr<int> b(raw); // WRONG
Correct: auto a = std::make_shared<int>(9); auto b = a;
    • unique_ptr: exclusive owner; move to transfer.
    • shared_ptr: shared owner; reference-counted lifetime.
    • weak_ptr: observer; lock() to obtain temporary shared ownership.
    • Control block is implementation machinery; do not depend on its exact layout.
    • Cycles of strong ownership must be redesigned, often with weak_ptr.

PART 3 — LAMBDAS AND CALLABLE OBJECTS
Timing: 30 minutes. Teach callable first, then show that a lambda is an unnamed function object whose captures become closure state.
3.1 Callable objects
A callable is anything invocable with function-call syntax: ordinary function, function pointer, functor, lambda, or wrapper such as std::function. Callables are used for algorithms, callbacks, event handlers, sorting predicates, asynchronous work and embedded event processing.
3.2 Functors
A functor is an object whose class overloads operator(). It can store state in data members.
#include <iostream>
class Multiplier {
    int factor;
public:
    explicit Multiplier(int f) : factor(f) {}
    int operator()(int value) const { return value * factor; }
};
int main()
{
    Multiplier times3(3);
    std::cout << times3(10) << '\\n';
}
Output: 30. times3(10) is equivalent to times3.operator()(10). A named functor is useful for reusable stateful behaviour.
3.3 Lambda basics
A lambda is an unnamed function object written where behaviour is needed. General shape: [capture](parameters) specifiers -> return_type { body }. The compiler generates a unique closure type with an operator().
#include <iostream>
int main()
{
    auto add = [](int a, int b) { return a + b; };
    std::cout << add(4, 6) << '\\n';
}
Output: 10. auto stores the closure object.
3.4 Capture forms
Syntax
Meaning
Important lifetime point
[]
Capture nothing
Only parameters and globals available
[x]
Capture x by value
Closure owns a copy
[&x]
Capture x by reference
Referenced object must remain alive
[=]
Default capture by value
Copies odr-used locals; beware implicit this capture rules
[&]
Default capture by reference
Closure must not outlive referenced locals
[this]
Capture this pointer
Containing object must remain alive
[*this]
Copy current object (C++17)
Closure has a snapshot copy

#include <iostream>
int main()
{
    int value = 10;
    auto byValue = [value]() { return value; };
    auto byReference = [&value]() { return value; };
    value = 25;
    std::cout << byValue() << '\\n';
    std::cout << byReference() << '\\n';
}
Output: 10 then 25. Value capture copied the value when closure was created; reference capture observes the original variable.
3.5 Capture lifetime and dangling references
A reference capture does not extend the lifetime of the referenced variable. Returning a closure that captures a local by reference is dangerous:
#include <functional>
std::function<int()> makeBad()
{
    int local = 42;
    return [&local]() { return local; }; // dangling reference after return
}
After makeBad returns, local is destroyed. Invoking the returned callable accesses an object whose lifetime has ended: undefined behaviour. Do not promise a particular output.
Safe: capture by value.
#include <functional>
#include <iostream>
std::function<int()> makeGood()
{
    int local = 42;
    return [local]() { return local; };
}
int main()
{
    auto getValue = makeGood();
    std::cout << getValue() << '\\n';
}
Output: 42. The closure owns a copy. [this] is also a lifetime hazard because it captures a pointer to the containing object; the object must outlive callback use. [*this] (C++17) captures a copy/snapshot.
3.6 mutable lambda
The closure's operator() is const by default. mutable permits modifying by-value captured state; it does not modify the original variable.
#include <iostream>
int main()
{
    int start = 5;
    auto counter = [start]() mutable { return ++start; };
    std::cout << counter() << '\\n';
    std::cout << counter() << '\\n';
    std::cout << start << '\\n';
}
Output: 6, 7, 5. The closure's private copy changes; original start remains 5.
3.7 Init-capture (C++14)
Init-capture creates closure state from an expression. It can rename a capture, compute a value, or move a resource into the closure.
#include <iostream>
#include <memory>
#include <utility>
int main()
{
    auto resource = std::make_unique<int>(88);
    auto callback = [owned = std::move(resource)]() {
        std::cout << *owned << '\\n';
    };
    std::cout << std::boolalpha << (resource == nullptr) << '\\n';
    callback();
}
Output: true then 88. The unique_ptr is moved into the closure; the closure now owns it. Useful for deferred tasks/callbacks if callback lifetime is also controlled.
3.8 Generic lambdas (C++14)
Using auto in a lambda parameter makes its call operator a template, so one closure accepts different types.
#include <iostream>
#include <string>
int main()
{
    auto print = [](const auto& value) { std::cout << value << '\\n'; };
    print(123);
    print(3.14);
    print(std::string("hello"));
}
Output: 123, 3.14, hello. C++20 concepts can constrain accepted argument types.
3.9 std::function
std::function is a type-erased wrapper that can store compatible functions, function pointers, functors and lambdas. Its signature defines the callable interface.
#include <functional>
#include <iostream>
int add(int a, int b) { return a + b; }
int main()
{
    std::function<int(int,int)> operation = add;
    std::cout << operation(2, 8) << '\\n';
    operation = [](int a, int b) { return a * b; };
    std::cout << operation(2, 8) << '\\n';
}
Output: 10 then 16. Use it for callback fields or APIs needing one stable callable type. Type erasure/indirection and possible allocation can add overhead; small-object optimization may avoid allocation for some targets, but is implementation-dependent. Templates/auto parameters can avoid type erasure for local generic code.
3.10 std::bind
std::bind creates a callable adaptor: it binds some arguments now and leaves placeholders for arguments supplied later. Lambdas are often clearer for new code.
#include <functional>
#include <iostream>
int subtract(int a, int b) { return a - b; }
int main()
{
    using namespace std::placeholders;
    auto subtractFrom100 = std::bind(subtract, 100, _1);
    std::cout << subtractFrom100(30) << '\\n';
}
Output: 70. _1 is the first argument supplied later. std::bind has copy/reference rules; std::ref can request reference passing. Equivalent lambda:
auto subtractFrom100 = [](int value) { return subtract(100, value); };
3.11 std::invoke (C++17)
std::invoke gives generic code one consistent way to call functions, functors, lambdas, and pointers to member functions/data.
#include <functional>
#include <iostream>
struct Sensor { int read() const { return 123; } };
int add(int a, int b) { return a + b; }
int main()
{
    Sensor sensor;
    std::cout << std::invoke(add, 4, 5) << '\\n';
    std::cout << std::invoke(&Sensor::read, sensor) << '\\n';
}
Output: 9 then 123. It handles the invocation rules for member pointers as well as ordinary callables.
3.12 Callable selection
Callable
Good fit
Function
Named stateless operation
Function pointer
C callback or simple runtime-selected function
Functor
Reusable callable type with explicit state
Lambda
Local callback/behaviour near its use
std::function
Type-erased callable stored behind a stable signature
std::bind
Argument adaptation; often a lambda is clearer
std::invoke
Uniform generic invocation, including member pointers

    • Capture by value for an owned snapshot; by reference only with a guaranteed lifetime.
    • Move-only captures can make the closure move-only.
    • Generic lambdas use auto parameters and templated call operators.
    • std::function is useful but may add type-erasure overhead.

PART 4 — MODERN SYNTAX AND INITIALIZATION
Timing: 25 minutes. Focus on what each syntax means and the surprising overload-resolution/narrowing rules.
4.1 Initialization forms
Form
Example
Notes
Copy initialization
int a = 10;
Copy-initialization rules
Direct initialization
int a(10);
Directly initializes from expression
Copy-list initialization
int a = {10};
List-init with copy-list rules
Direct-list initialization
int a{10};
List-init with direct-list rules
Value initialization
int a{};
For int, produces zero
Default initialization
int a;
Local built-in int is indeterminate until assigned

C++11 introduced list initialization. Braces are not merely another spelling of every old form: they reject narrowing and can prefer initializer_list constructors.
#include <iostream>
struct Point { int x; int y; };
int main()
{
    int a = 10;
    int b(20);
    int c = {30};
    int d{40};
    int zero{};
    Point p{3, 4};
    std::cout << a << ' ' << b << ' ' << c << ' '
              << d << ' ' << zero << '\\n';
    std::cout << p.x << ',' << p.y << '\\n';
}
Output: 10 20 30 40 0 then 3,4.
4.2 Brace initialization
Braces initialize scalars, aggregates, arrays and class objects. They are useful for avoiding uninitialized built-in locals and for rejecting narrowing. But braces can select a different constructor than parentheses.
#include <iostream>
#include <vector>
int main()
{
    int count{};
    double ratio{0.75};
    std::vector<int> values{1, 2, 3};
    std::cout << count << ' ' << ratio << '\\n';
    for (int v : values) std::cout << v << ' ';
}
Output: 0 0.75 then 1 2 3.
4.3 initializer_list and constructor priority
std::initializer_list<T> is a lightweight view over compiler-created const T elements. List-initialization gives initializer_list constructors priority in relevant overload resolution.
#include <iostream>
#include <initializer_list>
class Values {
public:
    Values(int count, int value) {
        std::cout << "size/value: " << count << ',' << value << '\\n';
    }
    Values(std::initializer_list<int> items) {
        std::cout << "initializer_list: ";
        for (int item : items) std::cout << item << ' ';
        std::cout << '\\n';
    }
};
int main()
{
    Values a(3, 9);
    Values b{3, 9};
}
Output: size/value: 3,9; initializer_list: 3 9. Parentheses choose the two-int constructor; braces choose initializer_list. Its elements are const, so cannot be modified through the list. Adding an initializer_list overload can change existing brace-initialized call behaviour.
4.4 Narrowing conversions
List initialization rejects narrowing, such as floating-point to integer when information is lost. Ordinary copy initialization permits many such conversions, potentially losing information.
int a = 3.9;   // allowed; a becomes 3
// int b{3.9}; // compile-time error: narrowing
char c{65};    // valid if 65 is representable in char
// unsigned char d{300}; // error: not representable
Do not oversimplify: representability and constant-expression rules matter. Braces do not reject every conversion, only those classified as narrowing.
4.5 Structured bindings (C++17)
Structured bindings introduce names for elements of arrays, tuple-like objects and eligible aggregates. They improve readability when unpacking results.
#include <iostream>
#include <string>
#include <utility>
struct Result { int code; bool success; };
int main()
{
    std::pair<int, std::string> item{7, "ready"};
    auto [id, status] = item;
    Result result{200, true};
    auto [code, success] = result;
    std::cout << id << ' ' << status << '\\n';
    std::cout << code << ' ' << std::boolalpha << success << '\\n';
}
Output: 7 ready then 200 true.
auto [x, y] = pair;          // hidden entity initialized from pair; commonly copies
auto& [rx, ry] = pair;       // binds to original elements
const auto& [cx, cy] = pair; // read-only view; avoids copy
The names are bound to elements of a hidden entity. Choose auto& to modify the original and const auto& to read a potentially large object without copying.
4.6 if/switch initializers (C++17)
An init-statement declares a variable before the condition. Its scope is limited to the if/switch statement and associated branches.
#include <iostream>
#include <map>
#include <string>
int main()
{
    std::map<int, std::string> errors{{0,"OK"},{1,"Sensor fault"}};
    if (auto it = errors.find(1); it != errors.end())
        std::cout << it->second << '\\n';
    else
        std::cout << "Unknown error\\n";
 
    switch (int status = 0; status) {
        case 0: std::cout << "System ready\\n"; break;
        default: std::cout << "System fault\\n"; break;
    }
}
Output: Sensor fault; System ready. Variables stay close to the condition and do not leak into the surrounding scope.
4.7 Attributes
Attributes use [[...]] syntax. They provide diagnostics or optimization hints; they do not all change runtime behaviour or guarantee a hard compile failure.
#include <iostream>
[[nodiscard]] int checksum() { return 1234; }
 
[[deprecated("Use readSensorV2 instead")]]
int readSensor() { return 10; }
 
int main()
{
    [[maybe_unused]] int debugCode = 7;
    int result = checksum();
    std::cout << result << '\\n';
    std::cout << readSensor() << '\\n';
 
    for (int i = 0; i < 1; ++i) {
        if (i == 0) [[likely]]
            std::cout << "Normal path\\n";
        else [[unlikely]]
            std::cout << "Rare path\\n";
    }
}
Runtime output: 1234, 10, Normal path. Compiler may warn when nodiscard results are ignored or deprecated APIs are used. [[nodiscard]] requests a diagnostic, not a language-mandated hard error. [[maybe_unused]] suppresses unused warnings. [[likely]]/[[unlikely]] are hints, not guarantees; profile before using them.
4.8 Inline variables (C++17)
An inline variable can be defined identically in multiple translation units (for example, in a header) while denoting one entity, subject to the One Definition Rule. This solves a common header-only global definition problem. Inline here is not a promise of faster code.
// settings.h
#pragma once
struct Settings {
    inline static int retryCount = 3;
};
 
// main.cpp
#include <iostream>
#include "settings.h"
int main() {
    std::cout << Settings::retryCount << '\\n';
}
Output: 3. Before C++17, static data members commonly needed a separate out-of-class definition in one source file (subject to language-version exceptions). C++17 inline static members can be defined in the class; namespace-scope inline variables can also be defined in headers.
4.9 Syntax recap
    • Braces can prevent narrowing, but may select initializer_list constructors.
    • initializer_list elements are const.
    • Structured bindings: choose auto, auto& or const auto& deliberately.
    • if/switch init-statements constrain helper-variable scope.
    • Attributes communicate diagnostics/hints, not all hard guarantees.
    • inline variables solve multi-translation-unit definition issues; inline does not mean faster.

PART 5 — INTEGRATED EXAMPLE, PRACTICE AND RECAP
Use this example to connect ownership, borrowing, lambdas, std::function, if-init and structured bindings in a sensor-monitoring style program.
#include <iostream>
#include <functional>
#include <memory>
#include <string>
#include <utility>
 
struct Sensor {
    Sensor(std::string n, int v) : name(std::move(n)), value(v) {}
    std::string name;
    int value;
};
 
int main()
{
    auto sensor = std::make_unique<Sensor>("CabinTemp", 27);
    const Sensor& borrowed = *sensor; // non-owning reference
 
    const int threshold = 25;
    auto isHigh = [threshold](const Sensor& s) {
        return s.value > threshold;
    };
 
    std::function<void(const Sensor&)> report =
        [](const Sensor& s) {
            std::cout << s.name << " = " << s.value << '\\n';
        };
 
    report(borrowed);
 
    if (auto high = isHigh(borrowed); high)
        std::cout << "Temperature above threshold\\n";
 
    std::pair<std::string, int> status{"OK", 0};
    const auto& [label, code] = status;
    std::cout << label << ':' << code << '\\n';
}
Expected output:
CabinTemp = 27
Temperature above threshold
OK:0
Explain: sensor uniquely owns Sensor; borrowed refers to it without owning; lambda owns a copy of threshold; std::function stores a callable; high is scoped to the if; structured binding reads the pair by const reference.
Knowledge-check questions
    1. Why does destroying a raw pointer variable not release its allocated object?
    2. What is stack unwinding and how does it enable RAII?
    3. How does an owning pointer differ from a borrowed pointer?
    4. Why is unique_ptr movable but not copyable?
    5. When is shared_ptr justified, and when should it be avoided?
    6. What does weak_ptr::lock() return?
    7. How can shared_ptr cycles leak memory?
    8. Why must a custom deleter match the acquisition API?
    9. What is the difference between value and reference capture?
    10. Why is returning a lambda capturing a local by reference unsafe?
    11. What does init-capture enable?
    12. When is std::function useful and what overhead can it have?
    13. How does std::invoke help with member-function pointers?
    14. How can initializer_list affect constructor overload selection?
    15. Why does int x{3.5} fail while int x = 3.5 is allowed?
    16. When should structured bindings use auto&?
    17. What is the scope of a variable in an if initializer?
    18. Does [[nodiscard]] guarantee a hard compile error?
    19. What does inline mean for a C++17 variable?
    20. Why is inline not a performance promise?
Concise answer key
    • A raw pointer stores an address; deleting the pointer variable does not delete its pointee.
    • Stack unwinding destroys automatic objects in reverse construction order as scopes are exited.
    • An owner controls release/lifetime; a borrower only accesses and must obey the owner's lifetime.
    • Copying unique_ptr would duplicate exclusive ownership; moving transfers it.
    • Use shared_ptr only for genuinely shared lifetime; prefer unique ownership otherwise.
    • lock() returns shared_ptr<T> or empty shared_ptr; it attempts temporary shared ownership.
    • Mutual strong ownership prevents strong counts from reaching zero.
    • Wrong cleanup function can leak or cause undefined behaviour.
    • Value capture copies; reference capture observes the original and requires its lifetime.
    • The local is destroyed when the function returns; the closure would dangle.
    • Init-capture initializes closure state from expressions, including moving unique_ptr.
    • std::function offers type erasure; it may add indirection/allocation costs.
    • std::invoke provides uniform invocation for callable types and member pointers.
    • List initialization prefers initializer_list constructors in relevant overload resolution.
    • List initialization rejects narrowing conversions.
    • auto& binds to original elements and can avoid copies.
    • The variable is scoped to the if statement and its branches.
    • nodiscard requests a diagnostic; it is not inherently a mandatory hard error.
    • Inline permits compatible definitions across translation units to denote one entity.
    • Inline is an ODR/linkage concept here, not an optimization guarantee.
Trainer delivery tips
    • Ask learners to predict output before showing it.
    • Compile intentionally invalid snippets separately: copying unique_ptr and narrowing with braces.
    • Draw ownership arrows: solid arrow = owner; dashed arrow = borrower/observer.
    • For smart pointers, repeatedly ask who owns the object and what event ends its lifetime.
    • For lambdas, draw the closure as an object whose data members correspond to captures.
    • Clearly label Linux/POSIX socket examples and simulated/platform-specific hardware APIs.
    • Keep the integrated example for the final five-minute recap if earlier discussion runs long.
Final takeaway
The four topics are connected by one central idea: modern C++ makes lifetime, ownership, behaviour and initialization more explicit. RAII ties cleanup to object lifetime; smart pointers encode common ownership models; lambdas package behaviour with captured state; modern initialization and syntax make intent clearer and catch mistakes earlier. Experienced engineering is not just knowing syntax: it is explaining lifetime contracts, ownership transfer, exception paths, thread-safety boundaries and trade-offs.