# Modern C++ Detailed Notes (C++11, C++14, C++17)

Topics covered, from beginner to advanced:

1. RAII and ownership
2. Smart pointers
3. Lambdas and callable objects
4. Modern syntax and initialization

Each topic has these parts:
- **What is it?**
- **Why was it introduced?** (the problem it solves, and what each C++ version added)
- **Where and when is it used?** (real scenarios)
- **How to use it** (rules and a cheat sheet)
- **Programs** with output and a "what to notice" explanation. They run from beginner (C++11) through intermediate (C++14) to advanced (C++17).
- **Common mistakes** and a **summary**

How to compile and run:

```bash
g++ -std=c++11 -Wall -Wextra -pthread demo.cpp -o demo && ./demo
# use -std=c++14 or -std=c++17 for the other versions
```

(`-pthread` is only needed for programs that use threads. GCC 9 or newer is recommended for C++17.)

---
---

# TOPIC 1: RAII AND OWNERSHIP

## 1.1 What is it?

**RAII** stands for *Resource Acquisition Is Initialization*. It's a C++ idiom, and the name is a bit misleading. The core idea:

> Tie the lifetime of a *resource* to the lifetime of an *object*.
> The **constructor acquires** the resource and the **destructor releases** it.

A **resource** is anything you must give back after use:

| Resource | Acquire | Release |
|---|---|---|
| Heap memory | `new` | `delete` |
| File | `fopen` | `fclose` |
| Mutex | `lock()` | `unlock()` |
| Socket / DB connection | `connect` | `close` |
| GPU memory (CUDA) | `cudaMalloc` | `cudaFree` |
| Thread | `std::thread` | `join()` |

C++ guarantees that the destructor of a fully constructed local (stack) object runs when the scope ends. That holds on every exit path: normal end, `return`, `break`, `continue`, or an **exception** (stack unwinding). So if the release is in the destructor, it can't be forgotten.

**Ownership** answers one question: *who is responsible for releasing the resource?*

| Kind of ownership | How you express it | Meaning |
|---|---|---|
| Exclusive (unique) | `std::unique_ptr`, move-only RAII classes | Exactly one owner. Ownership moves with `std::move`. |
| Shared | `std::shared_ptr` | Many owners. The last one releases. |
| Non-owning (borrowing) | `T&`, `T*`, `std::weak_ptr`, `std::string_view` | Only uses the resource. Must never release it. Must not outlive the owner. |

## 1.2 Why was it introduced? (the problem it solves)

C had manual management. Every acquire needs a matching release on **every** path:

```cpp
void f() {
    FILE* fp = fopen("a.txt", "r");
    if (!fp) return;
    if (parse(fp) == ERROR) return;     // BUG: fp leaked (no fclose)
    process();                          // if this throws: fp leaked
    fclose(fp);
}
```

Problems with manual management:
- **Leaks** on early `return` or on an exception.
- **Double release** if two places think they own it.
- **Use after release** (dangling).
- Code becomes cluttered with cleanup (`goto cleanup`, nested ifs).

RAII moves cleanup into the destructor, so it's automatic and exception-safe.

**What each C++ version added to RAII:**

| Version | Feature | Why it matters for RAII / ownership |
|---|---|---|
| C++98 | Destructors, stack unwinding, `auto_ptr` | RAII idiom existed. `auto_ptr` was flawed because copying silently *stole* ownership. |
| **C++11** | **Move semantics** (`&&`, `std::move`) | Ownership can be transferred safely and cheaply, so RAII objects can be returned from functions and stored in containers. |
| C++11 | `std::unique_ptr` | Replaced `auto_ptr` with a move-only exclusive owner. |
| C++11 | `= delete`, `noexcept` | Forbid copying cleanly. Mark move operations as non-throwing. |
| C++11 | `std::lock_guard`, `std::unique_lock` | RAII for mutexes, with no forgotten `unlock()`. |
| **C++14** | `std::make_unique` | No raw `new` needed, and it's exception safe. |
| C++14 | `std::exchange`, generic lambdas | Simple move constructors. Generic scope guards. |
| **C++17** | **Guaranteed copy elision** | A function can return a RAII object that is *neither copyable nor movable*. |
| C++17 | CTAD + `std::scoped_lock` | Lock several mutexes deadlock-free: `std::scoped_lock lock(m1, m2);` |
| C++17 | `[[nodiscard]]` on a class | The compiler warns if a RAII object is created as a temporary and immediately destroyed. |
| C++17 | `std::uncaught_exceptions()` | Build `scope_fail` and `scope_success` guards (commit or rollback). |

## 1.3 Where and when is it used? (scenarios)

- **Memory**: `unique_ptr`, `shared_ptr`, `vector`, `string` (all are RAII).
- **Files and streams**: `std::ifstream`, `std::ofstream` close in their destructor.
- **Concurrency**: `lock_guard`, `scoped_lock`, `unique_lock`, joining thread wrappers.
- **Databases**: transaction objects that roll back unless `commit()` is called.
- **GPU and drivers**: wrappers around `cudaStream_t`, `cudaMalloc` buffers, device handles. Common in NVIDIA and autonomous-driving code.
- **Profiling and logging**: scope timers and "enter/exit" tracers.
- **Cleanup on any exit path**: scope guards (like Go's `defer`).

## 1.4 How to use it: rules and cheat sheet

1. **Never use naked `new`/`delete` in application code.** Wrap the resource in an object.
2. Acquire in the constructor. If acquisition fails, **throw**. Don't leave a half-valid object.
3. **Destructors must not throw.** They are `noexcept` by default.
4. Decide the copy policy:
   - Cannot be copied: `= delete` the copy operations. Movable: add move operations. This is the usual choice.
   - Deep copy: only if it makes sense.
5. Prefer the **Rule of Zero**: use members that are already RAII (`unique_ptr`, `vector`, `string`) and write no special member functions.
6. **Function parameter conventions:**

| Intent | Signature |
|---|---|
| Just use it (borrow) | `void f(const T&)` or `void f(T*)` |
| Take ownership (sink) | `void f(std::unique_ptr<T>)` |
| Hand over ownership (source) | `std::unique_ptr<T> make()` |
| Share ownership | `void f(std::shared_ptr<T>)` |

7. Members are destroyed in **reverse order of declaration**, and locals are destroyed in reverse order of construction.

## 1.5 Programs

### Program 1 (C++11 - Beginner): the problem without RAII vs the fix with RAII
```cpp
// C++11: manual new/delete leaks when an exception is thrown; RAII does not.
#include <iostream>
#include <stdexcept>

struct Resource {
    static int live;                                      // how many objects are alive
    Resource()  { ++live; std::cout << "  acquire (live=" << live << ")\n"; }
    ~Resource() { --live; std::cout << "  release (live=" << live << ")\n"; }
};
int Resource::live = 0;

void mayThrow(bool fail) {
    if (fail) throw std::runtime_error("boom");
}

void withRaii(bool fail) {
    Resource r;                  // acquired here, released when scope ends (always)
    mayThrow(fail);
}

void manual(bool fail) {
    Resource* r = new Resource;  // acquired here
    mayThrow(fail);              // exception: the delete below is SKIPPED
    delete r;                    // (intentional leak in this demo when fail == true)
}

int main() {
    std::cout << "RAII, with error:\n";
    try { withRaii(true); } catch (const std::exception& e) { std::cout << "  caught: " << e.what() << "\n"; }
    std::cout << "live after RAII = " << Resource::live << "\n";

    std::cout << "Manual, with error:\n";
    try { manual(true); } catch (const std::exception& e) { std::cout << "  caught: " << e.what() << "\n"; }
    std::cout << "live after manual = " << Resource::live << "  <-- LEAK\n";
    return 0;
}
```
Output:
```text
RAII, with error:
  acquire (live=1)
  release (live=0)
  caught: boom
live after RAII = 0
Manual, with error:
  acquire (live=1)
  caught: boom
live after manual = 1  <-- LEAK
```
**What to notice**
- In `withRaii` the destructor runs during **stack unwinding**, before the `catch` block executes, so `release` is printed before `caught`.
- In `manual` there is no `release` line. The `delete` was skipped, so the live counter stays at 1.
- This is the whole point of RAII: the cleanup code doesn't depend on the code path.

---

### Program 2 (C++11 - Intermediate): a movable, non-copyable owner (ownership transfer)
```cpp
// C++11: move-only RAII class. Copy is deleted, ownership moves with std::move.
#include <iostream>
#include <utility>
#include <vector>

class Connection {
public:
    explicit Connection(int id) : id_(id) { std::cout << "open #" << id_ << "\n"; }
    ~Connection() { release(); }

    Connection(const Connection&) = delete;               // exactly one owner
    Connection& operator=(const Connection&) = delete;

    Connection(Connection&& other) noexcept : id_(other.id_) { other.id_ = 0; }   // steal
    Connection& operator=(Connection&& other) noexcept {
        if (this != &other) {
            release();                                    // free what we own first
            id_ = other.id_;
            other.id_ = 0;                                // other no longer owns it
        }
        return *this;
    }

    bool valid() const { return id_ != 0; }
    int id() const { return id_; }

private:
    void release() {
        if (id_ != 0) { std::cout << "close #" << id_ << "\n"; id_ = 0; }
    }
    int id_;                                              // 0 means "owns nothing"
};

Connection makeConnection(int id) { return Connection(id); }          // source

void useAndKeep(Connection c, std::vector<Connection>& pool) {         // sink
    std::cout << "pooling #" << c.id() << "\n";
    pool.push_back(std::move(c));
}

int main() {
    std::cout << std::boolalpha;
    Connection a = makeConnection(1);
    Connection b(2);
    // Connection c = a;        // ERROR: copy constructor is deleted
    b = std::move(a);           // closes #2, takes over #1
    std::cout << "a valid? " << a.valid() << ", b id = " << b.id() << "\n";

    std::vector<Connection> pool;
    useAndKeep(Connection(3), pool);
    useAndKeep(std::move(b), pool);
    std::cout << "pool size = " << pool.size() << "\n";
    return 0;
}
```
Output:
```text
open #1
open #2
close #2
a valid? false, b id = 1
open #3
pooling #3
pooling #1
pool size = 2
close #3
close #1
```
**What to notice**
- The move constructor leaves the source in a valid but empty state (`id_ == 0`), so its destructor does nothing. That's what prevents a double close.
- `b = std::move(a)` first releases #2 (no leak), then takes over #1.
- Each connection is closed exactly once, at the end of `main`, when `pool` is destroyed.
- `std::vector` can hold this type only because it's movable. Copy-only or non-movable types can't be stored this way.

---

### Program 3 (C++11 - Advanced): RAII for locks (`std::lock_guard`) in multithreaded code
```cpp
// C++11: lock_guard releases the mutex automatically, even if the code throws or returns early.
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

class Counter {
public:
    void increment() {
        std::lock_guard<std::mutex> lock(m_);             // locks here
        ++value_;
    }                                                     // unlocks here, always
    int value() const {
        std::lock_guard<std::mutex> lock(m_);
        return value_;
    }
private:
    mutable std::mutex m_;
    int value_ = 0;
};

int main() {
    Counter counter;
    std::vector<std::thread> workers;
    for (int t = 0; t < 4; ++t) {
        workers.emplace_back([&counter] {
            for (int i = 0; i < 10000; ++i) counter.increment();
        });
    }
    for (auto& w : workers) w.join();                     // join before leaving main
    std::cout << "final value = " << counter.value() << "\n";
    return 0;
}
```
Output:
```text
final value = 40000
```
**What to notice**
- Without the lock this would be a data race and the result would vary from run to run. With it, the result is always 40000.
- Manual `m_.lock(); ... m_.unlock();` breaks if anything between them throws. The mutex would stay locked forever, which is a deadlock.
- `std::thread` is itself a trap. If a joinable thread is destroyed, the program calls `std::terminate`. You must `join()` or `detach()`. Many teams write a RAII "joining thread" wrapper for this reason (C++20 adds `std::jthread`).

---

### Program 4 (C++14 - Intermediate): `unique_ptr` with a custom deleter, plus ownership conventions
```cpp
// C++14: wrap a C resource (FILE*) in unique_ptr; show source / observer / sink functions.
#include <cstdio>
#include <iostream>
#include <memory>
#include <string>

struct FileCloser {
    void operator()(std::FILE* f) const {
        if (f) { std::fclose(f); std::cout << "[fclose]\n"; }
    }
};
using FilePtr = std::unique_ptr<std::FILE, FileCloser>;

// SOURCE: creates a resource and hands ownership to the caller.
FilePtr openFile(const std::string& path, const char* mode) {
    return FilePtr(std::fopen(path.c_str(), mode));
}

// OBSERVER: raw pointer = "I only use it, I do not own it".
void writeLine(std::FILE* f, const std::string& text) {
    std::fputs(text.c_str(), f);
    std::fputc('\n', f);
}

// SINK: takes ownership; the file is closed when this function ends.
void sink(FilePtr f) {
    std::cout << "sink took ownership\n";
    (void)f;
}

int main() {
    FilePtr f = openFile("ownership_demo.txt", "w");
    if (!f) { std::cout << "open failed\n"; return 1; }

    writeLine(f.get(), "hello");
    std::cout << "observer done, f still owns: " << (f ? "yes" : "no") << "\n";

    sink(std::move(f));                                   // explicit ownership transfer
    std::cout << "after sink, f owns: " << (f ? "yes" : "no") << "\n";

    auto numbers = std::make_unique<int[]>(3);            // C++14: array form, zero-initialized
    numbers[0] = 1; numbers[1] = 2; numbers[2] = 3;
    std::cout << "array sum = " << numbers[0] + numbers[1] + numbers[2] << "\n";
    return 0;
}
```
Output:
```text
observer done, f still owns: yes
sink took ownership
[fclose]
after sink, f owns: no
array sum = 6
```
**What to notice**
- `unique_ptr<T, Deleter>` turns *any* C-style resource into RAII. The deleter is just a callable.
- Function signatures document ownership: return `FilePtr` (source), take `FILE*` (observer), take `FilePtr` by value (sink).
- A sink forces the caller to write `std::move(...)`, so the ownership transfer is visible at the call site.
- C++14 `make_unique` removes the last reason to write `new` for the common case. `make_unique<int[]>(n)` also gives a zero-initialized array.

---

### Program 5 (C++17 - Advanced): guaranteed copy elision, `[[nodiscard]]`, and `scoped_lock`
```cpp
// C++17: return a NON-copyable, NON-movable RAII object from a factory; lock two mutexes safely.
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <utility>

class [[nodiscard]] ScopedLog {
public:
    explicit ScopedLog(std::string name) : name_(std::move(name)) { std::cout << "enter " << name_ << "\n"; }
    ~ScopedLog() { std::cout << "exit " << name_ << "\n"; }
    ScopedLog(const ScopedLog&) = delete;
    ScopedLog(ScopedLog&&) = delete;                       // not even movable
    ScopedLog& operator=(const ScopedLog&) = delete;
    ScopedLog& operator=(ScopedLog&&) = delete;
private:
    std::string name_;
};

// Compiles ONLY in C++17: the object is constructed directly in the caller's variable.
ScopedLog makeLog(std::string name) { return ScopedLog(std::move(name)); }

struct Account {
    explicit Account(int b) : balance(b) {}
    std::mutex m;
    int balance;
};

void transfer(Account& from, Account& to, int amount) {
    std::scoped_lock lock(from.m, to.m);                   // CTAD + deadlock-free multi-lock
    from.balance -= amount;
    to.balance += amount;
}

int main() {
    ScopedLog log = makeLog("main-work");
    // makeLog("ignored");   // warning: [[nodiscard]] - temporary would exit immediately

    Account a(100), b(100);
    std::thread t1([&] { for (int i = 0; i < 50; ++i) transfer(a, b, 1); });
    std::thread t2([&] { for (int i = 0; i < 20; ++i) transfer(b, a, 1); });
    t1.join();
    t2.join();

    std::cout << "transfer done: a=" << a.balance << " b=" << b.balance << "\n";
    return 0;
}
```
Output:
```text
enter main-work
transfer done: a=70 b=130
exit main-work
```
**What to notice**
- In C++11/14, `return ScopedLog(...)` fails to compile because the type has no copy or move constructor. In C++17 there is no temporary at all (**guaranteed elision**), so it works. This lets factories return pinned objects such as mutex-holding or address-sensitive types.
- `std::scoped_lock lock(from.m, to.m)` locks both mutexes using a deadlock-avoidance algorithm. With two plain `lock_guard`s and opposite transfer directions you can deadlock (t1 holds A and waits for B, t2 holds B and waits for A).
- Class-level `[[nodiscard]]` flags code such as `makeLog("x");`, which would create and instantly destroy the guard and is almost always a bug.

---

### Program 6 (C++17 - Advanced): scope guards that know if an exception is in flight
```cpp
// C++17: ScopeSuccess / ScopeFail via std::uncaught_exceptions() = automatic commit / rollback.
#include <exception>
#include <iostream>
#include <stdexcept>
#include <utility>

template <typename F>
class ScopeFail {                                          // runs F only if leaving due to an exception
public:
    explicit ScopeFail(F f) : f_(std::move(f)), count_(std::uncaught_exceptions()) {}
    ~ScopeFail() { if (std::uncaught_exceptions() > count_) f_(); }
private:
    F f_;
    int count_;
};

template <typename F>
class ScopeSuccess {                                       // runs F only on normal exit
public:
    explicit ScopeSuccess(F f) : f_(std::move(f)), count_(std::uncaught_exceptions()) {}
    ~ScopeSuccess() { if (std::uncaught_exceptions() <= count_) f_(); }
private:
    F f_;
    int count_;
};

void updateDatabase(bool failHalfway) {
    std::cout << "BEGIN\n";
    ScopeFail rollback([] { std::cout << "ROLLBACK\n"; });   // CTAD deduces ScopeFail<lambda>
    ScopeSuccess commit([] { std::cout << "COMMIT\n"; });

    std::cout << "step 1\n";
    if (failHalfway) throw std::runtime_error("disk full");
    std::cout << "step 2\n";
}

int main() {
    updateDatabase(false);
    try {
        updateDatabase(true);
    } catch (const std::exception& e) {
        std::cout << "caught: " << e.what() << "\n";
    }
    return 0;
}
```
Output:
```text
BEGIN
step 1
step 2
COMMIT
BEGIN
step 1
ROLLBACK
caught: disk full
```
**What to notice**
- The guards remember how many exceptions were already in flight on construction (`count_`). In the destructor, a higher count means we're unwinding because of a new exception.
- The same function body gets both behaviours with no `try/catch` and no flags. This is how transaction-style code stays clean.
- Before C++17 you could only ask `std::uncaught_exception()` (a bool), which was unreliable when guards were nested inside destructors.

## 1.6 Common mistakes

| Mistake | Fix |
|---|---|
| `new` in one place and `delete` in another | Wrap in `unique_ptr` or a RAII class. |
| Copying a RAII object with a raw handle (double close) | Delete copy, implement move. |
| `std::lock_guard<std::mutex>{m};` with no variable name | Name it: `std::lock_guard<std::mutex> lock(m);` |
| Two `new`s in one constructor body (the second throws, so the first leaks) | Hold each resource in its own RAII member. |
| A raw pointer outliving its owner (dangling) | Keep raw pointers short-lived. Use `weak_ptr` for long-lived observers. |
| Throwing from a destructor | Catch and log inside the destructor. |
| Forgetting `join()` on `std::thread` | Join in all paths, or use a RAII joiner. |

## 1.7 Summary
- RAII means the constructor acquires and the destructor releases. It gives automatic, exception-safe cleanup.
- Ownership is expressed by types: `unique_ptr` for exclusive, `shared_ptr` for shared, and references or raw pointers for borrowing.
- C++11 gave move semantics and `unique_ptr`. C++14 gave `make_unique`. C++17 gave guaranteed elision, `scoped_lock` with CTAD, `[[nodiscard]]`, and `uncaught_exceptions`.

---
---

# TOPIC 2: SMART POINTERS

## 2.1 What is it?

A **smart pointer** is a class template (header `<memory>`) that behaves like a pointer (`*p`, `p->member`) but **owns the object** it points to and deletes it automatically. It is the standard RAII wrapper for dynamic memory.

| Type | Ownership | Copyable? | Typical use |
|---|---|---|---|
| `std::unique_ptr<T>` | Exclusive (one owner) | No (move only) | Default choice. Factories, members, containers of polymorphic objects. |
| `std::shared_ptr<T>` | Shared (reference counted) | Yes | Truly shared lifetime: caches, graphs, async tasks. |
| `std::weak_ptr<T>` | None (observer of a `shared_ptr`) | Yes | Break cycles, caches, observers. |
| ~~`std::auto_ptr<T>`~~ | Broken transfer-on-copy | n/a | Deprecated in C++11, **removed in C++17**. |

Internals:
- `unique_ptr` is normally the size of one raw pointer and has **zero overhead**.
- `shared_ptr` holds two pointers: one to the object, one to a **control block** on the heap. The control block holds the strong count, the weak count and the deleter. The counts are atomic, so copying a `shared_ptr` costs more than copying a raw pointer.
- `make_shared<T>()` allocates the object and the control block in **one** allocation, which is faster and cache-friendlier.
- The thread-safety guarantee covers the control block only. Two threads may copy or destroy different `shared_ptr` instances that refer to the same object. The pointed-to object itself still needs its own synchronization.

## 2.2 Why was it introduced?

Raw owning pointers cause these problems:
- **Memory leaks** (forgotten `delete`, exceptions).
- **Double delete** (two owners).
- **Dangling pointers** (use after delete).
- **Unclear ownership**: does `T* p` own the object? You can't tell from the signature.

| Version | What was added | Reason |
|---|---|---|
| C++98 | `auto_ptr` | First attempt. Copy secretly moved ownership, so it broke in containers and algorithms. |
| **C++11** | `unique_ptr`, `shared_ptr`, `weak_ptr`, `make_shared`, `enable_shared_from_this`, custom deleters | Made possible by move semantics. `auto_ptr` deprecated. |
| **C++14** | `std::make_unique` | Symmetry with `make_shared`. No `new` in user code, and exception safe. |
| **C++17** | `shared_ptr<T[]>` support, `weak_from_this()`, `auto_ptr` removed | Arrays with `shared_ptr`. Safer `shared_from_this`. Function arguments are no longer interleaved, which fixes the classic `f(shared_ptr<A>(new A), g())` leak. |
| C++20 (for reference) | `make_shared<T[]>`, `make_unique_for_overwrite` | |

## 2.3 Where and when is it used?

- **Factories** returning polymorphic objects: `std::unique_ptr<Base> create(...)`.
- **Containers of polymorphic objects**: `std::vector<std::unique_ptr<Shape>>`.
- **Class members** that own an object: PIMPL idiom, `unique_ptr<Impl>`.
- **Trees**: `unique_ptr` for children, raw pointer or `weak_ptr` for the parent link.
- **Shared resources**: textures, configurations, caches (`shared_ptr`), with `weak_ptr` so a cache doesn't keep things alive forever.
- **Callbacks and observers**: store `weak_ptr` and skip listeners that have died.
- **Async and threads**: a `shared_ptr` captured in a lambda keeps the object alive until the task finishes.

## 2.4 How to use it: choosing one

```
Need to own an object?
  yes -> exactly one owner?  -> std::unique_ptr (default)
         several owners?     -> std::shared_ptr (only if really needed)
  no  -> just use it?        -> T& or T* (non-owning)
         observe a shared_ptr object that may disappear? -> std::weak_ptr
```

Cheat sheet:

| Task | Code |
|---|---|
| Create | `auto p = std::make_unique<T>(args);` / `auto s = std::make_shared<T>(args);` |
| Access | `p->member`, `*p`, `p.get()` (raw, non-owning) |
| Transfer | `auto q = std::move(p);` (p becomes null) |
| Release ownership | `T* raw = p.release();` (you must delete it) |
| Replace | `p.reset(new T)` / `p.reset()` (delete now) |
| Count | `s.use_count()` |
| From weak | `if (auto sp = w.lock()) { /* alive */ }` |
| Check expired | `w.expired()` |
| Custom deleter | `std::unique_ptr<FILE, decltype(&fclose)>` |

## 2.5 Programs

### Program 1 (C++11 - Beginner): `unique_ptr` basics
```cpp
// C++11: exclusive ownership, move, release, reset.
#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Sensor {
public:
    explicit Sensor(std::string name) : name_(std::move(name)) {
        std::cout << "Sensor " << name_ << " created\n";
    }
    ~Sensor() { std::cout << "Sensor " << name_ << " destroyed\n"; }
    void read() const { std::cout << name_ << " reading = 42\n"; }
    const std::string& name() const { return name_; }
private:
    std::string name_;
};

void useObserver(const Sensor& s) { s.read(); }              // borrows: does not own

std::unique_ptr<Sensor> makeSensor(const std::string& n) {   // C++11: no make_unique yet
    return std::unique_ptr<Sensor>(new Sensor(n));
}

int main() {
    std::unique_ptr<Sensor> a(new Sensor("lidar"));
    a->read();                       // -> works like a raw pointer
    (*a).read();                     // * works too
    useObserver(*a);                 // pass a reference, keep ownership

    auto b = makeSensor("radar");
    // std::unique_ptr<Sensor> c = b;            // ERROR: unique_ptr cannot be copied
    std::unique_ptr<Sensor> c = std::move(b);    // ownership moves to c
    std::cout << "b is " << (b ? "not null" : "null") << ", c owns " << c->name() << "\n";

    Sensor* raw = a.release();       // give up ownership WITHOUT deleting
    std::cout << "released a, a is " << (a ? "not null" : "null") << "\n";
    delete raw;                      // now WE must delete it

    c.reset(new Sensor("camera"));   // creates camera, then destroys radar
    std::cout << "end of main\n";
    return 0;                        // camera destroyed automatically
}
```
Output:
```text
Sensor lidar created
lidar reading = 42
lidar reading = 42
lidar reading = 42
Sensor radar created
b is null, c owns radar
released a, a is null
Sensor lidar destroyed
Sensor camera created
Sensor radar destroyed
end of main
Sensor camera destroyed
```
**What to notice**
- `std::move(b)` doesn't move anything by itself. It's a cast that allows `c` to steal from `b`. After the move, `b` is null.
- `release()` hands the raw pointer back, so you become responsible for deleting it. It's rarely used. `reset()` is the common way to replace or delete.
- `c.reset(new Sensor("camera"))` constructs the new object first (`camera created`) and then destroys the old one (`radar destroyed`).
- Functions that only *use* the object take `const Sensor&`, not a smart pointer.

---

### Program 2 (C++11 - Intermediate): `shared_ptr` and `weak_ptr` basics
```cpp
// C++11: shared ownership with reference counting; weak_ptr as a non-owning observer.
#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Document {
public:
    explicit Document(std::string title) : title_(std::move(title)) {
        std::cout << "Document " << title_ << " created\n";
    }
    ~Document() { std::cout << "Document " << title_ << " destroyed\n"; }
    const std::string& title() const { return title_; }
private:
    std::string title_;
};

class Editor {
public:
    explicit Editor(std::shared_ptr<Document> d) : doc_(std::move(d)) {}
    void edit() const { std::cout << "editing " << doc_->title() << "\n"; }
private:
    std::shared_ptr<Document> doc_;                         // shares ownership
};

int main() {
    std::cout << std::boolalpha;
    std::weak_ptr<Document> watcher;
    {
        std::shared_ptr<Document> doc = std::make_shared<Document>("report.txt");
        watcher = doc;                                       // observes, does not own
        std::cout << "count after create: " << doc.use_count() << "\n";

        Editor e1(doc);
        Editor e2(doc);
        std::cout << "count with 2 editors: " << doc.use_count() << "\n";
        e1.edit();
        e2.edit();
        std::cout << "watcher expired? " << watcher.expired() << "\n";

        doc.reset();                                         // main drops its share
        std::cout << "after doc.reset(), count: " << watcher.use_count() << "\n";
    }                                                        // editors die -> last owner gone
    std::cout << "watcher expired? " << watcher.expired() << "\n";

    if (std::shared_ptr<Document> locked = watcher.lock()) {
        std::cout << "still alive: " << locked->title() << "\n";
    } else {
        std::cout << "document is gone\n";
    }
    return 0;
}
```
Output:
```text
Document report.txt created
count after create: 1
count with 2 editors: 3
editing report.txt
editing report.txt
watcher expired? false
after doc.reset(), count: 2
Document report.txt destroyed
watcher expired? true
document is gone
```
**What to notice**
- `use_count` goes 1, then 3 (doc, e1, e2), then 2 after `doc.reset()`. The `Document` dies only when the **last** owner is gone, which here is `e1`, destroyed at the end of the block.
- `weak_ptr` does not change the count. To use the object you must call `lock()`, which returns a `shared_ptr`. It's empty if the object is gone. This avoids dangling access.
- Always test the result of `lock()` before use. The `if (auto p = w.lock())` pattern does that safely.

---

### Program 3 (C++11 - Advanced): the reference cycle problem and how `weak_ptr` fixes it
```cpp
// C++11: two shared_ptrs pointing at each other never reach count 0 (leak). Use weak_ptr for the back link.
#include <iostream>
#include <memory>

// ---- BAD: cycle of shared_ptr ----
struct Child;
struct Parent {
    std::shared_ptr<Child> child;
    ~Parent() { std::cout << "  Parent destroyed\n"; }
};
struct Child {
    std::shared_ptr<Parent> parent;                          // owning back-link = cycle
    ~Child() { std::cout << "  Child destroyed\n"; }
};

// ---- GOOD: back-link is weak ----
struct Child2;
struct Parent2 {
    std::shared_ptr<Child2> child;
    ~Parent2() { std::cout << "  Parent2 destroyed\n"; }
};
struct Child2 {
    std::weak_ptr<Parent2> parent;                           // non-owning back-link
    ~Child2() { std::cout << "  Child2 destroyed\n"; }
};

int main() {
    std::cout << std::boolalpha;
    std::cout << "Cycle with shared_ptr only:\n";
    std::weak_ptr<Parent> leakCheck;
    {
        auto p = std::make_shared<Parent>();
        auto c = std::make_shared<Child>();
        p->child = c;
        c->parent = p;
        leakCheck = p;
        std::cout << "  p.use_count=" << p.use_count() << " c.use_count=" << c.use_count() << "\n";
    }                                                        // locals die, but objects keep each other alive
    std::cout << "  after scope, leaked? " << !leakCheck.expired() << "\n";
    std::cout << "  (breaking cycle manually)\n";
    leakCheck.lock()->child->parent.reset();                 // cut one link so cleanup can happen

    std::cout << "Cycle fixed with weak_ptr:\n";
    {
        auto p = std::make_shared<Parent2>();
        auto c = std::make_shared<Child2>();
        p->child = c;
        c->parent = p;
        std::cout << "  p.use_count=" << p.use_count() << " c.use_count=" << c.use_count() << "\n";
    }                                                        // everything is destroyed here
    return 0;
}
```
Output:
```text
Cycle with shared_ptr only:
  p.use_count=2 c.use_count=2
  after scope, leaked? true
  (breaking cycle manually)
  Parent destroyed
  Child destroyed
Cycle fixed with weak_ptr:
  p.use_count=1 c.use_count=2
  Parent2 destroyed
  Child2 destroyed
```
**What to notice**
- In the bad version, `Parent` keeps `Child` alive and `Child` keeps `Parent` alive, so neither count ever reaches 0. This is a leak that no tool based on scope will catch.
- With `weak_ptr` the back-link doesn't count, so `p.use_count()` is 1 and `Parent2` is destroyed when `p` goes out of scope.
- Design rule: **owners point down or forward with `shared_ptr` (or `unique_ptr`); back-links, parent links and observers use `weak_ptr` or raw pointers.**

---

### Program 4 (C++14 - Intermediate): `make_unique`, factories, polymorphic containers
```cpp
// C++14: make_unique in a factory; vector<unique_ptr<Base>>; generic lambda sort; convert to shared_ptr.
#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual std::string name() const = 0;
};

class Circle : public Shape {
public:
    explicit Circle(double r) : r_(r) {}
    double area() const override { return 3.14159 * r_ * r_; }
    std::string name() const override { return "circle"; }
private:
    double r_;
};

class Square : public Shape {
public:
    explicit Square(double s) : s_(s) {}
    double area() const override { return s_ * s_; }
    std::string name() const override { return "square"; }
private:
    double s_;
};

std::unique_ptr<Shape> makeShape(const std::string& kind, double size) {
    if (kind == "circle") return std::make_unique<Circle>(size);   // derived -> base conversion
    if (kind == "square") return std::make_unique<Square>(size);
    return nullptr;
}

int main() {
    std::vector<std::pair<std::string, double>> specs{
        {"circle", 1.0}, {"square", 3.0}, {"circle", 2.0}, {"triangle", 4.0}};

    std::vector<std::unique_ptr<Shape>> shapes;
    for (const auto& spec : specs) {
        auto s = makeShape(spec.first, spec.second);
        if (!s) { std::cout << "unknown shape '" << spec.first << "'\n"; continue; }
        shapes.push_back(std::move(s));
    }

    std::sort(shapes.begin(), shapes.end(),
              [](const auto& a, const auto& b) { return a->area() > b->area(); });   // generic lambda

    for (const auto& s : shapes)
        std::cout << s->name() << " area = " << s->area() << "\n";

    std::shared_ptr<Shape> shared = std::move(shapes[0]);     // unique -> shared when sharing is needed
    auto another = shared;
    std::cout << "biggest is a " << shared->name() << ", use_count = " << shared.use_count() << "\n";
    std::cout << "shapes[0] is null? " << std::boolalpha << (shapes[0] == nullptr) << "\n";
    return 0;
}
```
Output:
```text
unknown shape 'triangle'
circle area = 12.5664
square area = 9
circle area = 3.14159
biggest is a circle, use_count = 2
shapes[0] is null? true
```
**What to notice**
- `make_unique<Circle>` returned as `unique_ptr<Shape>` converts implicitly (derived to base). The base class needs a **virtual destructor** or the delete would be undefined behaviour.
- `std::vector<std::unique_ptr<...>>` is the standard way to hold polymorphic objects. The vector owns them and can be sorted, because `unique_ptr` is movable.
- A `unique_ptr` can always be converted to a `shared_ptr` (by move). The reverse is not possible. This is why factories should return `unique_ptr`: the caller decides whether to share.
- `make_unique` is safer than `unique_ptr<T>(new T(...))` in expressions such as `f(unique_ptr<A>(new A), g())` on pre-C++17 compilers.

---

### Program 5 (C++17 - Intermediate): `shared_ptr<T[]>`, `weak_from_this`, `if` with initializer
```cpp
// C++17: shared_ptr to arrays, enable_shared_from_this + weak_from_this, if-with-initializer on lock().
#include <iostream>
#include <memory>

class Connection : public std::enable_shared_from_this<Connection> {
public:
    explicit Connection(int id) : id_(id) { std::cout << "Connection " << id_ << " opened\n"; }
    ~Connection() { std::cout << "Connection " << id_ << " closed\n"; }
    std::weak_ptr<Connection> handle() { return weak_from_this(); }   // C++17
    int id() const { return id_; }
private:
    int id_;
};

int main() {
    std::shared_ptr<int[]> data(new int[4]{1, 2, 3, 4});     // C++17: array support, delete[] is automatic
    int sum = 0;
    for (int i = 0; i < 4; ++i) sum += data[i];              // operator[] is available
    std::cout << "sum = " << sum << "\n";

    std::weak_ptr<Connection> h;
    {
        auto c = std::make_shared<Connection>(7);
        h = c->handle();
        if (auto sp = h.lock()) {
            std::cout << "handle valid, id=" << sp->id() << ", use_count=" << sp.use_count() << "\n";
        }
    }
    if (auto sp = h.lock(); !sp) {                           // C++17 if-with-initializer
        std::cout << "connection gone\n";
    }
    return 0;
}
```
Output:
```text
sum = 10
Connection 7 opened
handle valid, id=7, use_count=2
Connection 7 closed
connection gone
```
**What to notice**
- Before C++17, `shared_ptr<int>(new int[4])` would call `delete` instead of `delete[]` (undefined behaviour) unless you passed a custom deleter. `shared_ptr<int[]>` fixes this.
- A class that needs to hand out `shared_ptr` or `weak_ptr` to **itself** must inherit `enable_shared_from_this`. Never write `shared_ptr<T>(this)`, because that creates a second, independent control block and leads to a double delete.
- `weak_from_this()` returns an empty `weak_ptr` instead of throwing when the object is not owned by a `shared_ptr` (`shared_from_this()` throws `bad_weak_ptr`).
- `use_count()` is 2 inside the `if` because `c` and `sp` both own the object.

---

### Program 6 (C++17 - Advanced): an event bus that holds only `weak_ptr` subscribers
```cpp
// C++17: observers are stored as weak_ptr, so dead subscribers are skipped and pruned automatically.
#include <algorithm>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

class EventBus {
public:
    using Handler = std::function<void(const std::string&)>;

    void subscribe(const std::shared_ptr<Handler>& h) {
        std::scoped_lock lock(m_);                            // C++17 CTAD
        subs_.push_back(h);                                   // stored as weak_ptr: no ownership
    }

    void publish(const std::string& msg) {
        std::vector<std::shared_ptr<Handler>> live;
        {
            std::scoped_lock lock(m_);
            subs_.erase(std::remove_if(subs_.begin(), subs_.end(),
                                       [](const std::weak_ptr<Handler>& w) { return w.expired(); }),
                        subs_.end());                         // prune dead subscribers
            for (const auto& w : subs_)
                if (auto h = w.lock(); h) live.push_back(std::move(h));
        }
        for (const auto& h : live) (*h)(msg);                 // call outside the lock
    }

    std::size_t count() const {
        std::scoped_lock lock(m_);
        return subs_.size();
    }

private:
    mutable std::mutex m_;
    std::vector<std::weak_ptr<Handler>> subs_;
};

class Logger {
public:
    explicit Logger(std::string name) : name_(std::move(name)) {
        handler_ = std::make_shared<EventBus::Handler>(
            [this](const std::string& m) { std::cout << "[" << name_ << "] got: " << m << "\n"; });
    }
    Logger(const Logger&) = delete;                           // the handler captures 'this'
    Logger& operator=(const Logger&) = delete;
    std::shared_ptr<EventBus::Handler> handler() const { return handler_; }
private:
    std::string name_;
    std::shared_ptr<EventBus::Handler> handler_;
};

int main() {
    EventBus bus;
    auto a = std::make_unique<Logger>("A");
    auto b = std::make_unique<Logger>("B");
    bus.subscribe(a->handler());
    bus.subscribe(b->handler());
    std::cout << "subscribers: " << bus.count() << "\n";

    bus.publish("first");

    b.reset();                                                // B dies, no unsubscribe needed
    bus.publish("second");
    std::cout << "subscribers after prune: " << bus.count() << "\n";
    return 0;
}
```
Output:
```text
subscribers: 2
[A] got: first
[B] got: first
[A] got: second
subscribers after prune: 1
```
**What to notice**
- The bus **doesn't own** its listeners. The `Logger` owns its handler (`shared_ptr`), and the bus only has a `weak_ptr`. When `b` dies, the bus notices on the next `publish` and removes the entry. No dangling callbacks and no manual `unsubscribe`.
- `lock()` is called under the mutex, but the callbacks run **outside** it. This avoids deadlock if a handler calls `subscribe()`. Holding a `shared_ptr` during the call also keeps the handler alive even if another thread resets the owner mid-call.
- This pattern (weak observer list) is common in UI frameworks, game engines and message buses.

## 2.6 Common mistakes

| Mistake | Why it's bad | Fix |
|---|---|---|
| `shared_ptr<T> a(raw); shared_ptr<T> b(raw);` | Two control blocks, so double delete | Create once. Copy the `shared_ptr`. |
| `shared_ptr<T>(this)` | Same as above | `enable_shared_from_this` |
| Using `shared_ptr` by default | Atomic count overhead, unclear lifetime | Start with `unique_ptr`. |
| Cycles of `shared_ptr` | Leak | Use `weak_ptr` for back-links. |
| `p.get()` stored and used after `p` is gone | Dangling pointer | Keep `get()` results short-lived. |
| `delete p.get()` | Double delete | Never. |
| `unique_ptr<T>(new T[n])` | `delete` instead of `delete[]` | `unique_ptr<T[]>` or `vector<T>` |
| Passing `shared_ptr` by value everywhere | Needless refcount traffic | Pass `const T&` or `T*` unless you share ownership. |
| Base class without virtual destructor | UB on delete through base | `virtual ~Base() = default;` |

## 2.7 Summary
- Smart pointers are RAII for heap objects: `unique_ptr` (exclusive, default), `shared_ptr` (shared, counted), `weak_ptr` (non-owning observer).
- C++11 introduced all three. C++14 added `make_unique`. C++17 added `shared_ptr<T[]>`, `weak_from_this` and removed `auto_ptr`.
- Prefer `make_unique` and `make_shared`. Break cycles with `weak_ptr`. Borrow with references.

---
---

# TOPIC 3: LAMBDAS AND CALLABLE OBJECTS

## 3.1 What is it?

A **callable** is anything you can call with `()`. C++ has several kinds:

| Callable | Example |
|---|---|
| Function (pointer) | `int add(int,int);` then `int (*fp)(int,int) = add;` |
| Functor (function object) | `struct AddN { int n; int operator()(int x) const { return x + n; } };` |
| **Lambda expression** | `[n](int x) { return x + n; }` |
| `std::function` | A type-erased wrapper that can hold any callable with a given signature |
| `std::bind` result | `std::bind(add, 100, _1)` |
| Member function pointer | `&Class::method` (called with `std::invoke`) |

A **lambda** is an inline, unnamed function written where it's needed. The compiler turns it into a hidden class (the **closure type**) with an `operator()`. The object you hold is the **closure**.

```
[ capture ] ( parameters ) specifiers -> return_type { body }
   |             |            |              |            |
   |             |            |              |            +-- the code
   |             |            |              +-- optional (deduced if omitted)
   |             |            +-- mutable, noexcept, constexpr (C++17)
   |             +-- like function parameters (auto allowed since C++14)
   +-- which outside variables the lambda can use, and how
```

**Capture forms:**

| Capture | Meaning |
|---|---|
| `[]` | Nothing captured |
| `[x]` | Copy of `x` (read-only unless `mutable`) |
| `[&x]` | Reference to `x` |
| `[=]` | Copy of everything used (and `this` pointer) |
| `[&]` | Reference to everything used |
| `[this]` | Captures the `this` pointer |
| `[*this]` | Copy of the whole object (**C++17**) |
| `[y = expr]` | **Init-capture** (**C++14**): a new variable initialized by `expr`. This is how you move-capture. |

## 3.2 Why was it introduced?

Before C++11, passing a custom action to an algorithm required writing a named **functor class**, often far from where it was used:

```cpp
struct IsGreaterThan {                         // C++98: 5 lines of boilerplate
    int limit;
    explicit IsGreaterThan(int l) : limit(l) {}
    bool operator()(int x) const { return x > limit; }
};
std::count_if(v.begin(), v.end(), IsGreaterThan(10));

// C++11:
std::count_if(v.begin(), v.end(), [](int x) { return x > 10; });
```

Lambdas also made callbacks, threads (`std::thread`, `std::async`), and the STL algorithms much more practical.

| Version | Added | Why |
|---|---|---|
| **C++11** | Lambdas (`[]`, captures, `mutable`), `std::function`, `std::bind`, lambdas to function pointers (captureless) | Inline callable code. A uniform type for callbacks. |
| **C++14** | Generic lambdas (`auto` parameters), init-capture (`[x = std::move(y)]`), return type deduction | Write one lambda for many types. Move-only captures. |
| **C++17** | `constexpr` lambdas, `[*this]`, `std::invoke`, `std::apply`, `std::not_fn`, deduction guides, `overloaded` idiom with `std::visit` | Compile-time lambdas. Safe object capture. Uniform way to call anything. |
| C++20 (for reference) | Templated lambdas `[]<typename T>(T x)`, `[=, this]` fix, captures in unevaluated contexts, default-constructible stateless lambdas | |

**Comparison of callable wrappers:**

| | Function pointer | Lambda / functor | `std::function` |
|---|---|---|---|
| Can capture state | No | Yes | Yes |
| Type | Fixed by signature | Unique unnamed type | One type per signature |
| Inlining by the compiler | Rarely | Usually | Rarely (type erasure, possible heap allocation) |
| Use as template parameter | Yes | Yes (fastest) | Yes (slower) |
| Typical use | C APIs, callbacks | STL algorithms, local logic | Stored callbacks of mixed origin |

## 3.3 Where and when is it used?

- **STL algorithms**: `sort`, `find_if`, `count_if`, `transform`, `remove_if`, `for_each`.
- **Callbacks**: button clicks, network events, completion handlers, timers.
- **Threads and async**: `std::thread([...]{ ... })`, `std::async`, thread pools (task queues store `std::function<void()>`).
- **Strategy pattern / dispatch tables**: `map<string, function<double(double,double)>>`.
- **RAII scope guards**: run a lambda at scope exit.
- **Lazy evaluation and deferred execution**.
- **Functional composition**: pipelines, currying, small adapters.
- **Visitors** for `std::variant` (`std::visit` with lambdas).
- **Compile-time computation** with `constexpr` lambdas.

## 3.4 How to use it: rules

1. Keep lambdas short. If it needs a name, a comment, or exceeds ~10 lines, make it a function.
2. **Capture explicitly** (`[x, &y]`) rather than `[=]` or `[&]`. It's clearer and prevents accidental captures.
3. Capture by **reference** only when the lambda won't outlive the variable. A lambda that is returned, stored, or run on another thread must capture by **value**.
4. A by-value capture is **const** inside the lambda. Add `mutable` to modify the lambda's own copy (the outside variable is unaffected).
5. For templates and algorithms, take the callable as a template parameter (`F f`). Use `std::function` only when you must store callables of different types under one type.
6. Use `auto` parameters (C++14) for generic code, and `std::invoke` (C++17) when you must support member pointers as well.

## 3.5 Programs

### Program 1 (C++11 - Beginner): the lambda syntax tour
```cpp
// C++11: lambda syntax, return types, captures by value / by reference, mutable, use with STL.
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    // 1. Simplest lambda: no parameters, no capture
    auto hello = [] { std::cout << "Hello from a lambda\n"; };
    hello();

    // 2. Parameters and (deduced) return type
    auto add = [](int a, int b) { return a + b; };
    std::cout << "add(2,3) = " << add(2, 3) << "\n";

    // 3. Explicit return type with ->
    auto divide = [](int a, int b) -> double { return static_cast<double>(a) / b; };
    std::cout << "divide(7,2) = " << divide(7, 2) << "\n";

    // 4. Capture by value vs by reference
    int x = 10;
    auto byValue = [x]() { return x; };        // copy taken NOW
    auto byRef = [&x]() { return x; };         // sees later changes
    x = 20;
    std::cout << "byValue() = " << byValue() << ", byRef() = " << byRef() << "\n";

    // 5. Capture everything: [=] copies, [&] references
    int a = 1, b = 2;
    auto sumAll = [=]() { return a + b + x; };
    auto incAll = [&]() { ++a; ++b; };
    std::cout << "sumAll() = " << sumAll() << "\n";
    incAll();
    std::cout << "after incAll: a=" << a << " b=" << b << "\n";

    // 6. mutable: the closure may modify ITS OWN copy
    int count = 0;
    auto counter = [count]() mutable { return ++count; };
    int c1 = counter();
    int c2 = counter();
    int c3 = counter();
    std::cout << "mutable counter: " << c1 << " " << c2 << " " << c3
              << ", outer count=" << count << "\n";

    // 7. With STL algorithms
    std::vector<int> v{5, 3, 8, 1};
    std::sort(v.begin(), v.end(), [](int l, int r) { return l > r; });
    std::cout << "sorted desc:";
    for (int e : v) std::cout << ' ' << e;
    std::cout << "\n";

    int threshold = 4;
    auto bigger = std::count_if(v.begin(), v.end(), [threshold](int e) { return e > threshold; });
    std::cout << "elements > " << threshold << ": " << bigger << "\n";

    // 8. Immediately invoked lambda
    int sq = [](int n) { return n * n; }(7);
    std::cout << "immediately invoked: " << sq << "\n";
    return 0;
}
```
Output:
```text
Hello from a lambda
add(2,3) = 5
divide(7,2) = 3.5
byValue() = 10, byRef() = 20
sumAll() = 23
after incAll: a=2 b=3
mutable counter: 1 2 3, outer count=0
sorted desc: 8 5 3 1
elements > 4: 2
immediately invoked: 49
```
**What to notice**
- `byValue` took a copy when it was created (10). `byRef` reads the live variable (20). This is the most important idea about captures.
- `mutable` lets the lambda change its own copy (`1 2 3`), but the outer `count` stays `0`.
- Return type is deduced from the `return` statement. Use `-> double` when you need a specific type.
- Inside the lambda body you can only use what you captured (plus globals and statics).

---

### Program 2 (C++11 - Intermediate): every kind of callable behind one interface
```cpp
// C++11: function pointer, functor, lambda, std::bind, std::function, callback list.
#include <functional>
#include <iostream>
#include <string>
#include <vector>

int triple(int x) { return x * 3; }                                 // plain function

struct AddN {                                                        // functor
    int n;
    int operator()(int x) const { return x + n; }
};

int applyTwice(const std::function<int(int)>& f, int v) { return f(f(v)); }   // type-erased

template <typename F>
int applyTwiceT(F f, int v) { return f(f(v)); }                      // template: no erasure

int main() {
    int offset = 5;
    auto lambda = [offset](int x) { return x + offset; };
    std::function<int(int)> viaBind = std::bind(std::plus<int>(), std::placeholders::_1, 100);

    std::cout << "function pointer: " << applyTwice(triple, 2) << "\n";
    std::cout << "functor:          " << applyTwice(AddN{10}, 2) << "\n";
    std::cout << "lambda:           " << applyTwice(lambda, 2) << "\n";
    std::cout << "std::bind:        " << applyTwice(viaBind, 2) << "\n";
    std::cout << "template version: " << applyTwiceT(lambda, 2) << "\n";

    std::function<int(int)> empty;
    if (!empty) std::cout << "an empty std::function is falsy (calling it would throw)\n";

    // A list of callbacks (observer pattern)
    std::vector<std::function<void(const std::string&)>> listeners;
    int received = 0;
    listeners.push_back([](const std::string& m) { std::cout << "Logger: " << m << "\n"; });
    listeners.push_back([&received](const std::string&) { ++received; });

    for (const char* ev : {"event-1", "event-2"})
        for (auto& l : listeners) l(ev);
    std::cout << "received = " << received << "\n";
    return 0;
}
```
Output:
```text
function pointer: 18
functor:          22
lambda:           12
std::bind:        202
template version: 12
an empty std::function is falsy (calling it would throw)
Logger: event-1
Logger: event-2
received = 2
```
**What to notice**
- The same `applyTwice(f, v)` accepts five different callable kinds, because `std::function<int(int)>` can hold any of them.
- `applyTwiceT` takes the callable as a template parameter. The compiler knows the exact type and can inline it, so it's faster, but it generates one copy of the function per callable type.
- `std::function` is the right tool for **storing** callables of different types in one container (`listeners`). It costs an indirect call and may heap-allocate for large closures.
- The second listener captures `received` by reference and counts events. Because it only lives as long as `main`, a reference capture is safe.
- `std::bind` still works, but a lambda is almost always clearer (`[](int x){ return x + 100; }`).

---

### Program 3 (C++11 - Advanced): dispatch tables, returning closures, and `std::async`
```cpp
// C++11: strategy/dispatch table, factory that returns closures safely, parallel sum with async.
#include <functional>
#include <future>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <vector>

// Returns a closure. Capture by VALUE: a reference to 'factor' would dangle after return.
std::function<int(int)> makeMultiplier(int factor) {
    return [factor](int x) { return x * factor; };
}

int main() {
    // 1. Dispatch table: operation name -> callable
    std::map<std::string, std::function<double(double, double)>> ops;
    ops["add"] = [](double a, double b) { return a + b; };
    ops["sub"] = [](double a, double b) { return a - b; };
    ops["mul"] = [](double a, double b) { return a * b; };
    ops["div"] = [](double a, double b) { return b != 0 ? a / b : 0.0; };
    for (const auto& kv : ops)
        std::cout << kv.first << "(12, 4) = " << kv.second(12, 4) << "\n";

    // 2. Closure returned from a function
    auto times7 = makeMultiplier(7);
    std::cout << "times7(3) = " << times7(3) << "\n";

    // 3. Run two halves of a sum in parallel
    std::vector<int> data(1000);
    std::iota(data.begin(), data.end(), 1);                    // 1..1000
    auto mid = data.begin() + data.size() / 2;
    auto left  = std::async(std::launch::async, [&data, mid] { return std::accumulate(data.begin(), mid, 0); });
    auto right = std::async(std::launch::async, [&data, mid] { return std::accumulate(mid, data.end(), 0); });
    std::cout << "parallel sum = " << left.get() + right.get() << "\n";
    return 0;
}
```
Output:
```text
add(12, 4) = 16
div(12, 4) = 3
mul(12, 4) = 48
sub(12, 4) = 8
times7(3) = 21
parallel sum = 500500
```
**What to notice**
- A `map<string, function<...>>` replaces a long `if/else` or `switch` chain. New operations can be added at runtime. This is the strategy pattern in one line.
- `makeMultiplier` returns a closure that outlives the function call. It must capture `factor` **by value**. `[&factor]` would leave a dangling reference (undefined behaviour). This is the most common lambda bug.
- In `std::async`, capturing `data` by reference is fine because both futures finish (`get()`) before `data` is destroyed.
- C++11 lambdas can't use `auto` parameters. Writing a "returns a lambda" function required `std::function`. C++14 fixed that (next program).

---

### Program 4 (C++14 - Intermediate): generic lambdas, init-capture, move-capture, recursion
```cpp
// C++14: auto parameters, [name = expr] captures, move-only capture, return deduction, currying.
#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

int main() {
    // 1. Generic lambda: one lambda, many types
    auto print = [](const auto& value) { std::cout << "value: " << value << "\n"; };
    print(42);
    print(3.5);
    print(std::string("text"));

    // 2. Init-capture creates a new variable inside the closure
    auto counter = [n = 0]() mutable { return ++n; };
    int c1 = counter();
    int c2 = counter();
    std::cout << "counter: " << c1 << " " << c2 << "\n";

    int base = 10;
    auto addBase = [b = base * 2](int x) { return x + b; };       // computed at capture time
    std::cout << "addBase(5) = " << addBase(5) << "\n";

    // 3. Move-capture a move-only object (impossible in C++11)
    auto ptr = std::make_unique<std::string>("moved-in");
    auto owner = [p = std::move(ptr)]() { return *p + "!"; };
    std::cout << "owner() = " << owner() << ", ptr is " << (ptr ? "valid" : "null") << "\n";

    // 4. Return type deduction (all returns must give the same type)
    auto classify = [](int n) {
        if (n < 0) return std::string("negative");
        if (n == 0) return std::string("zero");
        return std::string("positive");
    };
    std::cout << "classify: " << classify(-5) << " " << classify(0) << " " << classify(9) << "\n";

    // 5. Recursion via a generic 'self' parameter
    auto fib = [](auto self, int n) -> int { return n < 2 ? n : self(self, n - 1) + self(self, n - 2); };
    std::cout << "fib(10) = " << fib(fib, 10) << "\n";

    // 6. A lambda that returns a lambda (currying)
    auto adder = [](int a) { return [a](int b) { return a + b; }; };
    std::cout << "adder(3)(4) = " << adder(3)(4) << "\n";

    // 7. Generic comparator with an algorithm
    std::vector<std::string> words{"pear", "fig", "banana", "kiwi"};
    std::stable_sort(words.begin(), words.end(),
                     [](const auto& a, const auto& b) { return a.size() < b.size(); });
    std::cout << "by length:";
    for (const auto& w : words) std::cout << ' ' << w;
    std::cout << "\n";
    return 0;
}
```
Output:
```text
value: 42
value: 3.5
value: text
counter: 1 2
addBase(5) = 25
owner() = moved-in!, ptr is null
classify: negative zero positive
fib(10) = 55
adder(3)(4) = 7
by length: fig pear kiwi banana
```
**What to notice**
- `const auto&` makes `print` a **template** under the hood: the compiler generates one `operator()` per argument type.
- `[n = 0]` declares a variable that exists only inside the closure. `[p = std::move(ptr)]` moves a `unique_ptr` into the closure, which makes the closure move-only. This is how you send a `unique_ptr` into a thread or task.
- Without return type deduction help, lambdas with several `return` statements must return the *same* type (hence `std::string(...)` everywhere).
- Lambdas can't name themselves. The `self` trick is the usual workaround for recursion.
- `stable_sort` keeps `pear` before `kiwi` (equal length). Plain `sort` may reorder equal elements.

---

### Program 5 (C++17 - Intermediate): `constexpr` lambdas, `[*this]`, `invoke`, `apply`, `not_fn`
```cpp
// C++17: compile-time lambdas, safe object capture, calling anything uniformly.
#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>

struct Sensor {
    std::string name;
    int reading = 0;

    auto makeSnapshot() const {                     // copies the whole object into the closure
        return [*this]() { return name + "=" + std::to_string(reading); };
    }
    auto makeLiveReader() const {                   // captures only the pointer: sees live data
        return [this]() { return reading; };
    }
};

int main() {
    Sensor s{"temp", 20};
    auto snap = s.makeSnapshot();
    auto live = s.makeLiveReader();
    s.reading = 99;
    std::cout << "snapshot: " << snap() << "\n";
    std::cout << "live reading: " << live() << "\n";

    // constexpr lambda: usable at compile time (implicitly constexpr when possible)
    constexpr auto cube = [](int x) { return x * x * x; };
    static_assert(cube(3) == 27);
    int table[cube(2)] = {};                        // array size computed by the lambda
    std::cout << "cube(3) = " << cube(3) << ", array size = " << sizeof(table) / sizeof(table[0]) << "\n";

    // std::invoke: one syntax for functions, lambdas, member functions and data members
    auto describe = [](const Sensor& sen, const std::string& prefix) { return prefix + sen.name; };
    std::cout << "invoke data member: " << std::invoke(&Sensor::reading, s) << "\n";
    std::cout << "invoke lambda: " << std::invoke(describe, s, "sensor:") << "\n";

    // std::apply: call a callable with the elements of a tuple as arguments
    auto args = std::make_tuple(2, 3, 4);
    std::cout << "apply: " << std::apply([](int a, int b, int c) { return a * b * c; }, args) << "\n";

    // std::not_fn: negate a predicate
    auto isEven = [](int x) { return x % 2 == 0; };
    std::vector<int> v{1, 2, 3, 4, 5, 6};
    std::cout << "odd count: " << std::count_if(v.begin(), v.end(), std::not_fn(isEven)) << "\n";
    return 0;
}
```
Output:
```text
snapshot: temp=20
live reading: 99
cube(3) = 27, array size = 8
invoke data member: 99
invoke lambda: sensor:temp
apply: 24
odd count: 3
```
**What to notice**
- `[*this]` copies the object, so the closure stays valid even if the original `Sensor` is destroyed. This matters for async work and callbacks that outlive the object. `[this]` only copies the pointer: it sees live data but dangles if the object dies.
- A lambda is automatically `constexpr` when its body allows it, so it can be used in `static_assert` and for array sizes.
- `std::invoke` is what generic library code uses so it works with *any* callable, including pointers to members.
- `std::apply` unpacks a tuple into arguments. It's the bridge between `std::tuple` and function calls.
- `std::not_fn` replaces the old `std::not1` and `std::not2`.

---

### Program 6 (C++17 - Advanced): `overloaded` visitors and variadic pipelines
```cpp
// C++17: overloaded{...} + std::visit over a variant; fold-expression function pipeline.
#include <iostream>
#include <string>
#include <variant>
#include <vector>

// Combine several lambdas into ONE callable object.
template <class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template <class... Ts> overloaded(Ts...) -> overloaded<Ts...>;      // deduction guide (needed in C++17)

// Chain any number of callables: pipeline(f, g, h)(x) == h(g(f(x)))
template <typename... Fs>
auto pipeline(Fs... fs) {
    return [=](auto x) {
        ((x = fs(x)), ...);                                         // fold over the comma operator, in order
        return x;
    };
}

int main() {
    using Value = std::variant<int, double, std::string>;
    std::vector<Value> data{1, 2.5, std::string("abc"), 4};

    double total = 0;
    std::size_t chars = 0;
    for (const auto& v : data) {
        std::visit(overloaded{
            [&](int i)                { total += i; },
            [&](double d)             { total += d; },
            [&](const std::string& s) { chars += s.size(); }
        }, v);
    }
    std::cout << "total = " << total << ", chars = " << chars << "\n";

    auto addOne = [](int v) { return v + 1; };
    auto twice  = [](int v) { return v * 2; };
    auto square = [](int v) { return v * v; };
    auto process = pipeline(addOne, twice, square);
    std::cout << "pipeline(3) = " << process(3) << "\n";             // ((3+1)*2)^2
    return 0;
}
```
Output:
```text
total = 7.5, chars = 3
pipeline(3) = 64
```
**What to notice**
- `overloaded` inherits from every lambda and exposes all their `operator()`s with a C++17 **pack expansion in a using-declaration**. `std::visit` then picks the right lambda by overload resolution on the active type. The compiler **errors if you forget a type** in the variant, which is a big safety gain.
- The lambdas capture `total` and `chars` by reference (`[&]`), so a visitor can accumulate state.
- `((x = fs(x)), ...)` is a C++17 **fold expression** over the comma operator. It expands to `(x = f1(x)), (x = f2(x)), ...`, so the functions run left to right.
- A variadic function that returns a lambda is much shorter than writing a class template, and it's a good example of why lambdas replaced hand-written functors.

## 3.6 Common mistakes

| Mistake | Why it's bad | Fix |
|---|---|---|
| Returning or storing a lambda that captures locals by reference | Dangling reference (UB) | Capture by value or init-capture. |
| `[=]` in a member function and thinking it copies members | It captures `this` (a pointer), so the lambda dangles if the object dies | Use `[*this]` (C++17) or copy needed members. |
| Capturing a loop variable by reference in tasks run later | All tasks see the final value or a dead variable | Capture by value. |
| Forgetting `mutable` and then modifying a by-value capture | Compile error | Add `mutable`, or capture by reference if you want to change the outside variable. |
| Using `std::function` where a template parameter works | Extra overhead | Take `F&&` or `F` as a template parameter. |
| Calling an empty `std::function` | Throws `std::bad_function_call` | Check `if (f)` first. |
| Very long lambdas inside algorithm calls | Hard to read | Give it a name or make it a function. |
| Several `return`s of different types without `-> T` | Compile error | Specify the return type. |

## 3.7 Summary
- A lambda is a short inline function object: `[captures](params){ body }`. It produces a unique closure type.
- Captures decide the lifetime rules: by value (copy, safe), by reference (live, must not outlive), init-capture (C++14, supports move), `[*this]` (C++17, object copy).
- C++11 introduced lambdas, `std::function` and `std::bind`. C++14 added generic lambdas and init-capture. C++17 added `constexpr` lambdas, `[*this]`, `invoke`, `apply`, `not_fn`, and the `overloaded` visitor idiom.

---
---

# TOPIC 4: MODERN SYNTAX AND INITIALIZATION

## 4.1 What is it?

"Modern C++" refers to the language features added from C++11 onward that make code shorter, safer and more expressive: type deduction (`auto`), uniform initialization (`{}`), range-based `for`, `nullptr`, `enum class`, `constexpr`, structured bindings, `if constexpr`, and more.

**Initialization** is how an object gets its first value. Before C++11 there were many inconsistent forms. Modern C++ adds a **uniform** one (braces) and fixes several traps.

**The initialization forms:**

| Form | Example | Notes |
|---|---|---|
| Default | `int a;` | Built-in types are **uninitialized** (garbage). Class types call their default constructor. |
| Value | `int a{};` or `int a = int();` | Built-in types become **zero**. |
| Direct | `int a(5);` | Can be confused with a function declaration (most vexing parse). |
| Copy | `int a = 5;` | |
| **List / brace (C++11)** | `int a{5};` or `vector<int> v{1,2,3};` | Works for everything. **Rejects narrowing conversions.** |
| Aggregate | `Point p{1, 2};` | Plain struct with public members. |
| Default member initializer (C++11) | `int retries = 3;` inside a class | Defaults for every constructor. |
| Delegating constructor (C++11) | `A() : A(0) {}` | |

**Narrowing** is a conversion that may lose information (`double` to `int`, `int` to `char` when the value doesn't fit). `int x = 3.5;` is accepted silently. `int x{3.5};` is a compile error.

## 4.2 Why was it introduced?

C++98 problems:
- Several different syntaxes for initialization, and you couldn't write `vector<int> v = {1, 2, 3};`.
- The **most vexing parse**: `Widget w();` declares a function, it does not create an object.
- `NULL` is just `0`, which causes wrong overload choices.
- Long iterator and type names; verbose loops; plain `enum` leaks names and converts to `int`.
- No way to compute values at compile time without template tricks.

| Version | Main features | Problem solved |
|---|---|---|
| **C++11** | `auto`, `decltype`, brace init and `initializer_list`, range-for, `nullptr`, `enum class`, `constexpr`, `using` aliases, `static_assert`, `= default`/`= delete`, `override`/`final`, in-class member init, delegating ctors, rvalue references, variadic templates, raw string literals, user-defined literals, trailing return types | The big modernization: less boilerplate, safer types, uniform init. |
| **C++14** | Return type deduction (`auto` functions, `decltype(auto)`), generic lambdas, binary literals `0b101`, digit separators `1'000'000`, variable templates, relaxed `constexpr` (loops and locals), `[[deprecated]]`, `std::make_unique`, `std::exchange`, `""s` and chrono literals `500ms` | Polishes C++11: fewer restrictions and nicer literals. |
| **C++17** | Structured bindings, `if`/`switch` with initializer, `if constexpr`, fold expressions, inline variables, nested namespaces `a::b::c`, CTAD, `std::optional`/`variant`/`any`/`string_view`/`filesystem`, `[[nodiscard]]`/`[[maybe_unused]]`/`[[fallthrough]]`, guaranteed copy elision | Express intent directly. Replace many template tricks and macros. |
| C++20 (for reference) | Concepts, ranges, coroutines, modules, `<=>`, designated initializers, `consteval`, `std::span`, `std::format` | |

## 4.3 Where and when is it used?

All of it, everywhere. Typical scenarios:

- **`auto` / range-for**: loops over containers, iterator types, lambdas, generic code.
- **Brace init**: initialize containers, structs, configuration objects. Prevent narrowing bugs in numeric code.
- **`nullptr`**: any pointer API. Never use `NULL` or `0`.
- **`enum class`**: states, error codes, flags where you don't want name clashes or implicit int conversion.
- **`constexpr`**: lookup tables, compile-time configuration, sizes, math constants, hashing.
- **Structured bindings**: iterating maps, returning several values (`tuple`, `pair`, `struct`).
- **`if constexpr`**: generic code that behaves differently by type (replaces SFINAE).
- **Fold expressions**: variadic helpers (sum, print, all/any).
- **`std::optional`**: functions that may not return a value (instead of sentinel values like `-1`).
- **`string_view`**: read-only string parameters without copying.

## 4.4 How to use it: guidelines

1. **Always initialize** variables. Prefer `T x{};` or `T x{value};`.
2. Use `auto` when the type is obvious from the right-hand side or is long (`auto it = m.find(k);`). Spell out the type when it improves readability.
3. Use braces `{}` for most initialization, but remember **list constructors are preferred**:
   - `std::vector<int> v(3, 1)` creates `{1, 1, 1}`.
   - `std::vector<int> v{3, 1}` creates `{3, 1}`.
4. Use `nullptr`, `enum class`, `override`, `= default`, `= delete`.
5. Prefer `constexpr` for anything computable at compile time.
6. Use `const auto&` in range-for to avoid copies: `for (const auto& item : items)`.
7. Use structured bindings for pairs, tuples and map entries.
8. Mark return values that must not be ignored with `[[nodiscard]]`.

## 4.5 Programs

### Program 1 (C++11 - Beginner): initialization forms, `auto`, `nullptr`, range-for
```cpp
// C++11: the basics of modern syntax and the traps of initialization.
#include <iostream>
#include <map>
#include <string>
#include <vector>

void f(int)   { std::cout << "f(int)\n"; }
void f(char*) { std::cout << "f(char*)\n"; }

class Config {
public:
    Config() = default;                               // keep the compiler-generated default constructor
    explicit Config(int r) : retries(r) {}
    int retries = 3;                                  // default member initializers (C++11)
    std::string host = "localhost";
    bool verbose{false};
};

int main() {
    // 1. Initialization forms
    int b{};                 // value-initialized -> 0   (plain 'int a;' would be garbage)
    int c = 5;               // copy
    int d(6);                // direct
    int e{7};                // brace
    std::cout << "b=" << b << " c=" << c << " d=" << d << " e=" << e << "\n";

    // 2. Narrowing: braces catch lossy conversions
    double pi = 3.14159;
    int truncated = pi;      // silently loses .14159
    // int bad{pi};          // compile error: narrowing conversion
    std::cout << "truncated=" << truncated << "\n";

    // 3. Parentheses vs braces with std::vector
    std::vector<int> v1(3, 1);   // 3 elements, each 1   -> {1, 1, 1}
    std::vector<int> v2{3, 1};   // list of 2 elements   -> {3, 1}
    std::cout << "v1.size()=" << v1.size() << " v2.size()=" << v2.size() << "\n";

    // 4. nullptr fixes overload resolution
    f(0);                    // int
    f(nullptr);              // pointer (f(NULL) would be ambiguous or call f(int))

    // 5. In-class initializers
    std::cout << std::boolalpha;
    Config cfg;
    Config custom(10);
    std::cout << "cfg: retries=" << cfg.retries << " host=" << cfg.host << " verbose=" << cfg.verbose << "\n";
    std::cout << "custom: retries=" << custom.retries << "\n";

    // 6. auto and decltype
    auto x = 3.5;            // double
    decltype(x) y = 1;       // same type as x -> double
    std::cout << "y = " << y << "\n";

    // 7. Range-based for: by reference to modify, const reference to read
    for (auto& n : v2) n *= 2;
    std::cout << "doubled v2:";
    for (const auto& n : v2) std::cout << ' ' << n;
    std::cout << "\n";
    return 0;
}
```
Output:
```text
b=0 c=5 d=6 e=7
truncated=3
v1.size()=3 v2.size()=2
f(int)
f(char*)
cfg: retries=3 host=localhost verbose=false
custom: retries=10
y = 1
doubled v2: 6 2
```
**What to notice**
- `std::vector<int> v1(3, 1)` and `v2{3, 1}` look similar but mean different things. Braces prefer an `initializer_list` constructor.
- `int bad{pi};` is rejected because it loses information. That protects you from silent numeric bugs.
- `Config() = default;` is needed once you declare another constructor, otherwise the default one disappears.
- `for (auto& n : v2)` modifies elements. `for (const auto& n : v2)` reads without copying. Plain `for (auto n : v2)` copies each element, which is wasteful for big types.
- Another trap: `Config c();` does **not** create an object. It declares a function. Use `Config c;` or `Config c{};`.

---

### Program 2 (C++11 - Intermediate): the C++11 toolbox
```cpp
// C++11: enum class, constexpr, using aliases, initializer_list, =delete, variadic templates,
//        trailing return types, raw string literals, user-defined literals, static_assert.
#include <initializer_list>
#include <iostream>
#include <map>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

enum class Level { Low = 1, Medium, High };                 // scoped, strongly typed

const char* toString(Level l) {
    switch (l) {
        case Level::Low:    return "Low";
        case Level::Medium: return "Medium";
        case Level::High:   return "High";
    }
    return "?";
}

constexpr int factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }   // C++11: single return only

constexpr double operator"" _km(long double v) { return static_cast<double>(v) * 1000.0; }   // user-defined literal

template <typename T> using NameMap = std::map<std::string, T>;                  // alias template

class Unique {                                              // non-copyable type
public:
    Unique() = default;
    Unique(const Unique&) = delete;
    Unique& operator=(const Unique&) = delete;
};

class Range {                                               // brace-initializable with any number of values
public:
    Range(std::initializer_list<int> values) : values_(values) {}
    int sum() const { int s = 0; for (int x : values_) s += x; return s; }
    std::size_t size() const { return values_.size(); }
private:
    std::vector<int> values_;
};

template <typename T> T sumAll(T v) { return v; }                                // variadic template (recursion)
template <typename T, typename... Rest> T sumAll(T first, Rest... rest) { return first + sumAll(rest...); }

auto makePair() -> std::pair<int, std::string> { return {1, "one"}; }            // trailing return type + braced return

int main() {
    Level lv = Level::Medium;
    std::cout << "level = " << toString(lv) << " (" << static_cast<int>(lv) << ")\n";

    static_assert(factorial(5) == 120, "factorial must work at compile time");
    int table[factorial(3)] = {};
    std::cout << "factorial(5) = " << factorial(5)
              << ", table size = " << sizeof(table) / sizeof(table[0]) << "\n";

    std::cout << "2.5_km = " << 2.5_km << " m\n";

    NameMap<int> ages{{"Ann", 31}, {"Raj", 28}};
    std::cout << "Raj is " << ages["Raj"] << "\n";

    Range r{1, 2, 3, 4};
    std::cout << "Range size=" << r.size() << " sum=" << r.sum() << "\n";

    std::cout << "sumAll = " << sumAll(1, 2, 3, 4, 5) << "\n";

    auto p = makePair();
    std::cout << "pair: " << p.first << ", " << p.second << "\n";

    std::string path = R"(C:\temp\new_file.txt)";            // raw string: no escaping needed
    std::cout << "path: " << path << "\n";

    std::cout << std::boolalpha << "Unique copyable? "
              << std::is_copy_constructible<Unique>::value << "\n";
    return 0;
}
```
Output:
```text
level = Medium (2)
factorial(5) = 120, table size = 6
2.5_km = 2500 m
Raj is 28
Range size=4 sum=10
sumAll = 15
pair: 1, one
path: C:\temp\new_file.txt
Unique copyable? false
```
**What to notice**
- `enum class` doesn't leak `Low`, `Medium`, `High` into the surrounding scope and doesn't convert to `int` implicitly. You need `static_cast<int>`.
- `constexpr` functions run at compile time when given constant arguments. `static_assert` proves it, and the result can be used as an array size. In C++11 the body is restricted to one `return` (relaxed in C++14).
- An `initializer_list` constructor lets users write `Range r{1, 2, 3, 4}`, which is how `std::vector` works too.
- `= delete` turns misuse into a **compile error** (`Unique u2 = u1;` would not compile).
- A variadic template handles any number of arguments. C++17 fold expressions (Program 5) make it much shorter.
- Raw string literals `R"(...)"` are ideal for paths and regular expressions.

---

### Program 3 (C++14 - Intermediate): relaxed `constexpr`, variable templates, literals, return deduction
```cpp
// C++14: constexpr with loops, variable templates, 0b / ' literals, auto return, decltype(auto), ""s, 500ms, exchange.
#include <chrono>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

template <typename T>
constexpr T pi = T(3.14159265358979323846L);                 // variable template

constexpr int sumTo(int n) {                                  // C++14: loops and local variables allowed
    int total = 0;
    for (int i = 1; i <= n; ++i) total += i;
    return total;
}

constexpr bool isPrime(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; ++i)
        if (n % i == 0) return false;
    return true;
}

auto square(int x) { return x * x; }                          // return type deduced

template <typename C> decltype(auto) firstElement(C& c) { return c[0]; }   // returns a reference
template <typename C> auto firstCopy(C& c) { return c[0]; }                // returns a copy

[[deprecated("use square() instead")]] int oldSquare(int x) { return x * x; }   // warns if used

int main() {
    using namespace std::string_literals;
    using namespace std::chrono_literals;

    int flags = 0b1010'0101;                                  // binary literal + digit separator
    long big = 1'000'000'000L;
    std::cout << "flags=" << flags << ", big=" << big << "\n";

    constexpr int s100 = sumTo(100);
    static_assert(isPrime(97), "97 is prime");
    std::cout << std::boolalpha;
    std::cout << "sumTo(100) = " << s100 << ", isPrime(97) = " << isPrime(97) << "\n";

    std::cout << "circle area (r=2) = " << pi<double> * 2 * 2 << "\n";
    std::cout << "square(7) = " << square(7) << "\n";

    std::vector<int> v{1, 2, 3};
    firstElement(v) = 99;                                     // modifies v[0] (reference returned)
    auto copy = firstCopy(v);
    copy = -1;                                                // modifies only the copy
    std::cout << "v[0] after firstElement(v)=99: " << v[0] << ", copy = " << copy << "\n";

    auto name = "C++14"s;                                     // std::string literal
    std::cout << "size of \"C++14\"s = " << name.size() << "\n";

    auto timeout = 1500ms;                                    // chrono literal
    std::cout << "timeout = " << timeout.count() << " ms = "
              << std::chrono::duration_cast<std::chrono::seconds>(timeout).count() << " s\n";

    int old = 5;
    int prev = std::exchange(old, 10);                        // set new value, return old one
    std::cout << "exchange: prev=" << prev << ", now=" << old << "\n";
    return 0;
}
```
Output:
```text
flags=165, big=1000000000
sumTo(100) = 5050, isPrime(97) = true
circle area (r=2) = 12.5664
square(7) = 49
v[0] after firstElement(v)=99: 99, copy = -1
size of "C++14"s = 5
timeout = 1500 ms = 1 s
exchange: prev=5, now=10
```
**What to notice**
- In C++11 `sumTo` and `isPrime` would have to be written recursively with a single `return`. C++14 allows normal loops in `constexpr` code, so compile-time code reads like runtime code.
- `pi<float>` and `pi<double>` come from **one** variable template, so no more `static constexpr` members inside class templates.
- `decltype(auto)` keeps the exact returned type, including references. `auto` strips references and copies. That's the difference between `firstElement` and `firstCopy`.
- `0b1010'0101` and `1'000'000'000L` make bit masks and large numbers readable. The `'` is ignored by the compiler.
- `500ms`, `2s`, `"text"s` are standard literal suffixes, which makes time and string code much clearer.
- `[[deprecated("message")]]` gives a compiler warning at every use, which is the right way to retire an API.
- `std::exchange` is the standard tool for writing move constructors and "take the old value and reset" code.

---

### Program 4 (C++17 - Intermediate): structured bindings, `if`/`switch` initializers, attributes, CTAD, `string_view`
```cpp
// C++17: nested namespace, inline variable, structured bindings, if/switch with initializer,
//        [[nodiscard]], [[fallthrough]], [[maybe_unused]], optional, CTAD, string_view.
#include <array>
#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

namespace company::project {                                  // nested namespace definition
    inline constexpr int kMaxUsers = 100;                     // inline variable: safe in headers
}

struct Point3 { double x, y, z; };

[[nodiscard]] std::optional<int> parseDigit(char c) {         // caller must look at the result
    if (c >= '0' && c <= '9') return c - '0';
    return std::nullopt;
}

std::tuple<std::string, int, double> getRecord() { return {"Ann", 31, 5.5}; }

int main() {
    [[maybe_unused]] int debugCounter = 0;                    // no 'unused variable' warning

    auto [name, age, height] = getRecord();                   // structured binding from a tuple
    std::cout << "name=" << name << " age=" << age << " height=" << height << "\n";

    Point3 p{1.0, 2.0, 3.0};
    auto [x, y, z] = p;                                       // from a struct
    std::cout << "point sum = " << x + y + z << "\n";

    std::array<int, 3> arr{10, 20, 30};
    auto [a0, a1, a2] = arr;                                  // from an array
    std::cout << "array: " << a0 << ' ' << a1 << ' ' << a2 << "\n";

    std::map<std::string, int> stock{{"apple", 3}, {"pear", 0}};
    for (const auto& [item, qty] : stock)                     // from map entries
        std::cout << item << ": " << qty << "\n";

    if (auto it = stock.find("apple"); it != stock.end())     // if with initializer: 'it' lives only here
        std::cout << "apple qty = " << it->second << "\n";

    switch (auto n = stock.size(); n) {                       // switch with initializer
        case 0:  std::cout << "empty\n"; break;
        case 1:  std::cout << "single, ";
                 [[fallthrough]];                             // intentional fall-through
        case 2:  std::cout << "few items\n"; break;
        default: std::cout << "many\n";
    }

    if (auto d = parseDigit('7'); d) std::cout << "digit = " << *d << "\n";
    if (auto d = parseDigit('x'); !d) std::cout << "'x' is not a digit\n";

    std::pair pr{1, 2.5};                                     // CTAD: pair<int, double>
    std::vector nums{1, 2, 3};                                // CTAD: vector<int>
    std::cout << "CTAD: pair(" << pr.first << ", " << pr.second << "), vector size " << nums.size() << "\n";

    std::string_view sv = "hello structured world";           // non-owning view, no copy
    auto firstWord = sv.substr(0, sv.find(' '));
    std::cout << "first word: " << firstWord << "\n";

    std::cout << "max users = " << company::project::kMaxUsers << "\n";
    return 0;
}
```
Output:
```text
name=Ann age=31 height=5.5
point sum = 6
array: 10 20 30
apple: 3
pear: 0
apple qty = 3
few items
digit = 7
'x' is not a digit
CTAD: pair(1, 2.5), vector size 3
first word: hello
max users = 100
```
**What to notice**
- Structured bindings replace `.first/.second`, `std::get<0>`, and `std::tie`. `for (const auto& [k, v] : map)` is the idiomatic loop.
- `if (init; condition)` keeps the helper variable inside the `if` scope. That makes lookups tidy and avoids stale variables.
- `std::optional<int>` says "maybe an int" in the type. It's much clearer than returning `-1` as a magic value. `[[nodiscard]]` makes ignoring the result a warning.
- CTAD (class template argument deduction) lets you write `std::vector nums{1,2,3}` without `<int>`.
- `std::string_view` passes or slices strings with no allocation. Don't keep one longer than the string it views.
- `inline constexpr` variables fix the old ODR problem for constants defined in headers.

---

### Program 5 (C++17 - Advanced): `if constexpr`, fold expressions, aggregate CTAD, guaranteed elision, `variant`
```cpp
// C++17: compile-time branching, fold expressions, deduction guide, non-movable return, variant, inline variable.
#include <iostream>
#include <string>
#include <string_view>
#include <type_traits>
#include <variant>
#include <vector>

// if constexpr: only the matching branch is compiled for each T
template <typename T>
std::string describe(const T& v) {
    if constexpr (std::is_integral_v<T>)                            return "int:" + std::to_string(v);
    else if constexpr (std::is_floating_point_v<T>)                 return "float:" + std::to_string(v);
    else if constexpr (std::is_convertible_v<const T&, std::string_view>) return "text:" + std::string(v);
    else                                                            return "unknown";
}

// fold expressions: no recursion needed for variadic templates
template <typename... Args> auto sum(Args... a)          { return (a + ...); }
template <typename... Args> bool allPositive(Args... a)  { return ((a > 0) && ...); }
template <typename... Args> void printAll(const Args&... a) {
    std::size_t i = 0;
    ((std::cout << (i++ ? ", " : "") << a), ...);
    std::cout << "\n";
}

// Aggregate + deduction guide: lets 'Box b{42};' deduce Box<int>
template <typename T> struct Box { T value; };
template <typename T> Box(T) -> Box<T>;

// Non-copyable, non-movable type that can still be returned by value in C++17
struct NoCopy {
    explicit NoCopy(int v) : value(v) {}
    NoCopy(const NoCopy&) = delete;
    NoCopy(NoCopy&&) = delete;
    int value;
};
NoCopy makeNoCopy() { return NoCopy(7); }

inline int globalCounter = 0;                                       // inline variable: one definition across files

int main() {
    std::cout << std::boolalpha;
    std::cout << "describe(42) = "    << describe(42) << "\n";
    std::cout << "describe(2.5) = "   << describe(2.5) << "\n";
    std::cout << "describe(\"hello\") = " << describe("hello") << "\n";
    std::cout << "describe(vector) = " << describe(std::vector<int>{1, 2}) << "\n";

    std::cout << "sum(1,2,3,4) = " << sum(1, 2, 3, 4) << "\n";
    std::cout << "allPositive(1,2,3) = " << allPositive(1, 2, 3) << "\n";
    std::cout << "allPositive(1,-2,3) = " << allPositive(1, -2, 3) << "\n";
    std::cout << "printAll: ";
    printAll(1, "two", 3.5);

    Box b{42};
    Box s{std::string("hi")};
    std::cout << "Box: " << b.value << ", " << s.value << "\n";

    NoCopy n = makeNoCopy();
    std::cout << "NoCopy via elision: " << n.value << "\n";

    std::variant<int, std::string> v = 5;
    v = std::string("now text");
    std::cout << "variant holds string? " << std::holds_alternative<std::string>(v) << ": ";
    std::visit([](const auto& x) { std::cout << x << "\n"; }, v);

    ++globalCounter;
    ++globalCounter;
    std::cout << "globalCounter = " << globalCounter << "\n";
    return 0;
}
```
Output:
```text
describe(42) = int:42
describe(2.5) = float:2.500000
describe("hello") = text:hello
describe(vector) = unknown
sum(1,2,3,4) = 10
allPositive(1,2,3) = true
allPositive(1,-2,3) = false
printAll: 1, two, 3.5
Box: 42, hi
NoCopy via elision: 7
variant holds string? true: now text
globalCounter = 2
```
**What to notice**
- `if constexpr` discards the non-matching branches **at compile time**. In `describe<int>` the `std::string(v)` line is never compiled, so it can't cause an error. A plain `if` would try to compile all branches. This replaces most SFINAE and `enable_if` tricks.
- `(a + ...)` is a **unary right fold**. `((a > 0) && ...)` folds with `&&`. `(expr, ...)` folds over the comma operator, which is the standard way to "do something for each argument."
- For aggregates like `Box`, C++17 needs a **deduction guide** (`Box(T) -> Box<T>`) for CTAD. C++20 deduces it automatically.
- `NoCopy n = makeNoCopy();` compiles only in C++17. The returned object is built directly in `n` with no copy or move.
- `std::variant` is a type-safe union. `holds_alternative` checks the active type, and `visit` applies a callable to whatever is stored.

## 4.6 Common mistakes

| Mistake | Why it's bad | Fix |
|---|---|---|
| `int x;` then using `x` | Uninitialized, undefined behaviour | `int x{};` |
| `vector<int> v(5, 1)` vs `v{5, 1}` confusion | Different element counts | Know that braces prefer `initializer_list`. |
| `Widget w();` | Declares a function (most vexing parse) | `Widget w;` or `Widget w{};` |
| Using `NULL` or `0` for pointers | Wrong overload, ambiguity | `nullptr` |
| `for (auto x : bigObjects)` | Copies every element | `for (const auto& x : bigObjects)` |
| `auto` for everything | Hides intent, may deduce a proxy type (`vector<bool>`) | Use `auto` when the type is clear. |
| `std::string_view` stored beyond the source string's life | Dangling view | Store `std::string` if you need ownership. |
| Plain `enum` constants clashing or converting to `int` | Name clashes, silent conversions | `enum class` |
| Expecting `constexpr` to always run at compile time | It only must if used in a constant context | Use `constexpr` variables or `static_assert` to force it. |
| Relying on `auto x{1};` meaning an `initializer_list` | Behaviour changed across standards (it's `int` in C++17-style) | Write `auto x = 1;` |

## 4.7 Summary
- Modern C++ means safer and shorter code: always initialize, use `{}` (which rejects narrowing), `auto`, range-for, `nullptr`, `enum class`, `override`, `= delete`.
- C++11 laid the foundation. C++14 polished it (relaxed `constexpr`, generic lambdas, literals, `make_unique`). C++17 added expressiveness (structured bindings, `if constexpr`, fold expressions, `optional`/`variant`/`string_view`, CTAD, guaranteed elision).
- Prefer compile-time checks (`static_assert`, `constexpr`, `if constexpr`, `[[nodiscard]]`) over runtime surprises.

---
---

# QUICK REFERENCE: WHAT WAS ADDED WHEN

| Area | C++11 | C++14 | C++17 |
|---|---|---|---|
| RAII / ownership | Move semantics, `unique_ptr`, `lock_guard`, `= delete` | `make_unique`, `std::exchange` | Guaranteed elision, `scoped_lock`, class `[[nodiscard]]`, `uncaught_exceptions` |
| Smart pointers | `unique_ptr`, `shared_ptr`, `weak_ptr`, `make_shared` | `make_unique` | `shared_ptr<T[]>`, `weak_from_this`, `auto_ptr` removed |
| Lambdas / callables | Lambdas, `std::function`, `std::bind` | Generic lambdas, init-capture, return deduction | `constexpr` lambdas, `[*this]`, `invoke`, `apply`, `not_fn`, `overloaded` + `visit` |
| Modern syntax / init | `auto`, `{}`, `nullptr`, `enum class`, `constexpr`, range-for | Relaxed `constexpr`, variable templates, `0b`, `1'000`, `""s`, `500ms` | Structured bindings, `if`/`switch` init, `if constexpr`, fold expressions, CTAD, `optional`/`variant`/`string_view` |
