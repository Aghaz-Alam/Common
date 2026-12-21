# C++ Notes: C++11 / C++14 / C++17 (10 topics, 30 programs)

Compile and run any program:

```bash
g++ -std=c++11 demo.cpp -o demo && ./demo   # use -std=c++14 or -std=c++17 for the other versions
```

(GCC 9+ is needed for the C++17 `std::reduce`, `std::transform_reduce` and `std::for_each_n` calls.)

---

# 1. Classes and initialization

**Key points**
- Use a member initializer list rather than assigning in the constructor body.
- C++11 added delegating constructors, default member initializers and brace initialization.
- C++14 added `std::make_unique` and `auto` return-type deduction.
- C++17 added `inline static` members, structured bindings and `if` with an initializer.

### C++11
```cpp
// C++11: delegating ctor, member init list, default member initializer, brace init
#include <iostream>
#include <string>

class Student {
public:
    Student() : Student("Unknown", 0) {}                       // delegating constructor
    Student(const std::string& name, int age) : name_(name), age_(age) {}
    void print() const { std::cout << name_ << " (" << age_ << ")\n"; }

private:
    std::string name_;
    int age_ = 0;                                              // default member initializer
};

int main() {
    Student a;                 // default
    Student b("Alice", 20);    // parentheses
    Student c{"Bob", 22};      // uniform (brace) initialization
    a.print();
    b.print();
    c.print();
    return 0;
}
```
Output:
```text
Unknown (0)
Alice (20)
Bob (22)
```

### C++14
```cpp
// C++14: make_unique, auto return type deduction, default argument
#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Account {
public:
    explicit Account(std::string owner, double balance = 0.0)
        : owner_(std::move(owner)), balance_(balance) {}

    void deposit(double amount) { balance_ += amount; }
    auto balance() const { return balance_; }                   // deduced: double
    auto describe() const { return owner_ + " has balance "; }  // deduced: std::string

private:
    std::string owner_;
    double balance_;
};

int main() {
    auto acc = std::make_unique<Account>("Alice", 100.0);
    acc->deposit(50.0);
    std::cout << acc->describe() << acc->balance() << "\n";
    return 0;
}
```
Output:
```text
Alice has balance 150
```

### C++17
```cpp
// C++17: inline static member, structured bindings, if-with-initializer
#include <iostream>
#include <string>
#include <utility>

class Employee {
public:
    inline static int count = 0;                    // C++17: defined right in the class
    Employee(std::string name, int id) : name_(std::move(name)), id_(id) { ++count; }
    auto info() const { return std::pair<std::string, int>{name_, id_}; }

private:
    std::string name_;
    int id_;
};

int main() {
    Employee e1("Alice", 101);
    Employee e2("Bob", 102);

    auto [name, id] = e1.info();                    // structured bindings
    std::cout << name << " " << id << "\n";

    if (auto [n2, i2] = e2.info(); i2 > 100) {      // if with initializer
        std::cout << n2 << " has id > 100\n";
    }
    std::cout << "Total employees: " << Employee::count << "\n";
    return 0;
}
```
Output:
```text
Alice 101
Bob has id > 100
Total employees: 2
```

---

# 2. Inheritance and polymorphism

**Key points**
- A base class used polymorphically needs a `virtual` destructor.
- Mark overrides with `override`, and use `final` to stop further overriding.
- C++14 adds `make_unique` and generic lambdas for working with the objects.
- C++17 adds `[[nodiscard]]` and `std::variant` with `std::visit`, which gives polymorphism without a shared base class.

### C++11
```cpp
// C++11: abstract base, virtual, override, final, unique_ptr
#include <iostream>
#include <memory>
#include <vector>

class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual const char* name() const = 0;
};

class Circle final : public Shape {
public:
    explicit Circle(double r) : r_(r) {}
    double area() const override { return 3.14159 * r_ * r_; }
    const char* name() const override { return "Circle"; }
private:
    double r_;
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : w_(w), h_(h) {}
    double area() const override { return w_ * h_; }
    const char* name() const override { return "Rectangle"; }
private:
    double w_, h_;
};

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::unique_ptr<Shape>(new Circle(2.0)));        // no make_unique in C++11
    shapes.push_back(std::unique_ptr<Shape>(new Rectangle(3.0, 4.0)));

    for (const auto& s : shapes)
        std::cout << s->name() << " area = " << s->area() << "\n";    // dynamic dispatch
    return 0;
}
```
Output:
```text
Circle area = 12.5664
Rectangle area = 12
```

### C++14
```cpp
// C++14: make_unique + generic lambda over a polymorphic collection
#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Animal {
public:
    virtual ~Animal() = default;
    virtual std::string name() const = 0;
    virtual std::string sound() const = 0;
};

class Dog : public Animal {
public:
    std::string name() const override { return "Dog"; }
    std::string sound() const override { return "Woof"; }
};

class Cat : public Animal {
public:
    std::string name() const override { return "Cat"; }
    std::string sound() const override { return "Meow"; }
};

int main() {
    std::vector<std::unique_ptr<Animal>> zoo;
    zoo.push_back(std::make_unique<Dog>());
    zoo.push_back(std::make_unique<Cat>());

    std::for_each(zoo.begin(), zoo.end(), [](const auto& a) {      // generic lambda
        std::cout << a->name() << " says " << a->sound() << "\n";
    });
    return 0;
}
```
Output:
```text
Dog says Woof
Cat says Meow
```

### C++17
```cpp
// C++17: [[nodiscard]], virtual hierarchy AND std::variant/std::visit (no base class needed)
#include <iostream>
#include <memory>
#include <string>
#include <variant>
#include <vector>

struct Animal {
    virtual ~Animal() = default;
    [[nodiscard]] virtual std::string sound() const = 0;
};
struct Dog : Animal { std::string sound() const override { return "Woof"; } };
struct Cat : Animal { std::string sound() const override { return "Meow"; } };
struct Robot { std::string sound() const { return "Beep"; } };      // unrelated type

int main() {
    // 1) Classic runtime polymorphism
    std::vector<std::unique_ptr<Animal>> zoo;
    zoo.push_back(std::make_unique<Dog>());
    zoo.push_back(std::make_unique<Cat>());
    for (const auto& a : zoo)
        std::cout << "[virtual] " << a->sound() << "\n";

    // 2) Closed-set polymorphism with variant + visit
    std::vector<std::variant<Dog, Cat, Robot>> items{Dog{}, Cat{}, Robot{}};
    for (const auto& item : items)
        std::visit([](const auto& x) { std::cout << "[variant] " << x.sound() << "\n"; }, item);
    return 0;
}
```
Output:
```text
[virtual] Woof
[virtual] Meow
[variant] Woof
[variant] Meow
[variant] Beep
```

---

# 3. RAII and ownership

**Key points**
- RAII means you acquire a resource in the constructor and release it in the destructor.
- Cleanup runs on scope exit, including when an exception is thrown.
- Ownership is expressed with types: `unique_ptr` for a single owner, and `std::move` to transfer it.
- C++17 adds CTAD, so you can write `std::scoped_lock lock(m);` and write generic scope guards.

### C++11
```cpp
// C++11: RAII wrapper around FILE*, non-copyable, exception safe
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>

class FileHandle {
public:
    FileHandle(const std::string& path, const char* mode)
        : file_(std::fopen(path.c_str(), mode)) {
        if (!file_) throw std::runtime_error("cannot open " + path);
        std::cout << "opened " << path << "\n";
    }
    ~FileHandle() {
        if (file_) { std::fclose(file_); std::cout << "closed\n"; }
    }
    FileHandle(const FileHandle&) = delete;               // sole owner: no copies
    FileHandle& operator=(const FileHandle&) = delete;

    void write(const std::string& text) { std::fputs(text.c_str(), file_); }

private:
    std::FILE* file_;
};

int main() {
    {
        FileHandle f("raii_demo.txt", "w");
        f.write("Hello RAII\n");
        std::cout << "Leaving scope\n";
    }                                                     // file closed automatically

    try {
        FileHandle bad("/nonexistent/dir/x.txt", "w");
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
    return 0;
}
```
Output:
```text
opened raii_demo.txt
Leaving scope
closed
Error: cannot open /nonexistent/dir/x.txt
```

### C++14
```cpp
// C++14: ownership transfer with make_unique + std::move
#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Resource {
    std::string name;
    explicit Resource(std::string n) : name(std::move(n)) { std::cout << "acquire " << name << "\n"; }
    ~Resource() { std::cout << "release " << name << "\n"; }
};

std::unique_ptr<Resource> create(const std::string& n) {          // factory returns ownership
    return std::make_unique<Resource>(n);
}

void consume(std::unique_ptr<Resource> r) {                       // takes ownership
    std::cout << "consuming " << r->name << "\n";
}                                                                 // r destroyed here

int main() {
    auto a = create("A");
    auto b = create("B");

    consume(std::move(a));                                        // ownership moved into function
    std::cout << "a is " << (a ? "valid" : "null") << "\n";
    std::cout << "end of main\n";
    return 0;                                                     // b released here
}
```
Output:
```text
acquire A
acquire B
consuming A
release A
a is null
end of main
release B
```

### C++17
```cpp
// C++17: scoped_lock (CTAD) + generic ScopeGuard with class template argument deduction
#include <iostream>
#include <mutex>
#include <utility>

template <typename F>
class ScopeGuard {
public:
    explicit ScopeGuard(F f) : f_(std::move(f)) {}
    ~ScopeGuard() { if (active_) f_(); }
    void dismiss() { active_ = false; }
    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;
private:
    F f_;
    bool active_ = true;
};

int main() {
    std::mutex m;
    int counter = 0;
    {
        std::scoped_lock lock(m);                                 // CTAD: scoped_lock<std::mutex>
        ++counter;
        ScopeGuard g1([] { std::cout << "cleanup 1\n"; });        // CTAD: ScopeGuard<lambda>
        std::cout << "working, counter=" << counter << "\n";
    }

    ScopeGuard g2([] { std::cout << "cleanup 2 (never printed)\n"; });
    g2.dismiss();
    ScopeGuard g3([] { std::cout << "cleanup 3 at end of main\n"; });

    std::cout << "end of main\n";
    return 0;
}
```
Output:
```text
working, counter=1
cleanup 1
end of main
cleanup 3 at end of main
```

---

# 4. Rule of Three, Five and Zero

**Key points**
- **Rule of Three**: if you define a destructor, copy constructor or copy assignment, define all three.
- **Rule of Five**: also define the move constructor and move assignment.
- **Rule of Zero**: let standard types like `vector`, `string` and `unique_ptr` own resources, and write none of the five.

### C++11 (Rule of Three + Five, raw pointer)
```cpp
// C++11: all five special member functions with trace output
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>

class Buffer {
public:
    explicit Buffer(std::size_t n) : size_(n), data_(new int[n]()) { std::cout << "ctor(" << n << ")\n"; }
    ~Buffer() { delete[] data_; std::cout << "dtor\n"; }

    Buffer(const Buffer& o) : size_(o.size_), data_(new int[o.size_]) {            // copy ctor
        std::copy(o.data_, o.data_ + size_, data_);
        std::cout << "copy ctor\n";
    }
    Buffer& operator=(const Buffer& o) {                                           // copy assign
        std::cout << "copy assign\n";
        if (this != &o) {
            int* nd = new int[o.size_];
            std::copy(o.data_, o.data_ + o.size_, nd);
            delete[] data_;
            data_ = nd;
            size_ = o.size_;
        }
        return *this;
    }
    Buffer(Buffer&& o) noexcept : size_(o.size_), data_(o.data_) {                 // move ctor
        o.size_ = 0;
        o.data_ = nullptr;
        std::cout << "move ctor\n";
    }
    Buffer& operator=(Buffer&& o) noexcept {                                       // move assign
        std::cout << "move assign\n";
        if (this != &o) {
            delete[] data_;
            data_ = o.data_;
            size_ = o.size_;
            o.data_ = nullptr;
            o.size_ = 0;
        }
        return *this;
    }

    int& operator[](std::size_t i) { return data_[i]; }
    std::size_t size() const { return size_; }

private:
    std::size_t size_;
    int* data_;
};

int main() {
    Buffer a(3);
    a[0] = 10;
    Buffer b = a;              // copy ctor
    Buffer c(2);
    c = a;                     // copy assign
    Buffer d = std::move(a);   // move ctor
    Buffer e(1);
    e = std::move(b);          // move assign

    std::cout << "sizes: a=" << a.size() << " b=" << b.size() << " c=" << c.size()
              << " d=" << d.size() << " e=" << e.size() << "\n";
    std::cout << "d[0] = " << d[0] << "\n";
    return 0;
}
```
Output:
```text
ctor(3)
copy ctor
ctor(2)
copy assign
move ctor
ctor(1)
move assign
sizes: a=0 b=0 c=3 d=3 e=3
d[0] = 10
dtor
dtor
dtor
dtor
dtor
```

### C++14 (Rule of Five with copy-and-swap and `std::exchange`)
```cpp
// C++14: std::exchange in move ctor + copy-and-swap unified assignment
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>

class Buffer {
public:
    explicit Buffer(std::size_t n = 0) : size_(n), data_(n ? new int[n]() : nullptr) {}
    ~Buffer() { delete[] data_; }

    Buffer(const Buffer& o) : size_(o.size_), data_(o.size_ ? new int[o.size_] : nullptr) {
        std::copy(o.data_, o.data_ + o.size_, data_);
    }
    Buffer(Buffer&& o) noexcept
        : size_(std::exchange(o.size_, 0)), data_(std::exchange(o.data_, nullptr)) {}   // C++14

    Buffer& operator=(Buffer o) noexcept {          // by value: handles copy AND move assignment
        swap(o);
        return *this;
    }
    void swap(Buffer& o) noexcept {
        std::swap(size_, o.size_);
        std::swap(data_, o.data_);
    }

    int& operator[](std::size_t i) { return data_[i]; }
    const int& operator[](std::size_t i) const { return data_[i]; }
    std::size_t size() const { return size_; }

private:
    std::size_t size_;
    int* data_;
};

void show(const char* name, const Buffer& b) {
    std::cout << name << ": [";
    for (std::size_t i = 0; i < b.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << b[i];
    }
    std::cout << "]\n";
}

int main() {
    Buffer a(3);
    a[0] = 1; a[1] = 2; a[2] = 3;

    Buffer b = a;          // copy
    b[0] = 99;             // does not affect a (deep copy)
    Buffer c;
    c = a;                 // copy assignment via copy-and-swap

    show("a", a);
    show("b", b);
    show("c", c);

    Buffer d;
    d = std::move(a);      // move assignment via copy-and-swap
    show("d", d);
    show("a (moved-from)", a);
    return 0;
}
```
Output:
```text
a: [1 2 3]
b: [99 2 3]
c: [1 2 3]
d: [1 2 3]
a (moved-from): []
```

### C++17 (Rule of Zero)
```cpp
// C++17: Rule of Zero - no destructor/copy/move written, all correct automatically
#include <iostream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

class Document {
public:
    Document(std::string title, std::vector<int> pages)
        : title_(std::move(title)), pages_(std::move(pages)) {}

    const std::string& title() const { return title_; }
    std::size_t pageCount() const { return pages_.size(); }

private:
    std::string title_;          // members manage their own resources
    std::vector<int> pages_;
};

static_assert(std::is_copy_constructible_v<Document>);
static_assert(std::is_nothrow_move_constructible_v<Document>);

int main() {
    Document a("Report", {1, 2, 3});
    Document b = a;                    // copy (compiler-generated)
    Document c = std::move(a);         // move (compiler-generated)

    std::cout << "b: " << b.title() << " (" << b.pageCount() << " pages)\n";
    std::cout << "c: " << c.title() << " (" << c.pageCount() << " pages)\n";
    return 0;
}
```
Output:
```text
b: Report (3 pages)
c: Report (3 pages)
```

---

# 5. Smart pointers

**Key points**
- `unique_ptr` is exclusive ownership with no overhead.
- `shared_ptr` is reference-counted shared ownership.
- `weak_ptr` is a non-owning observer that breaks cycles.
- C++14 adds `make_unique` and custom deleters via `decltype`.
- C++17 adds `shared_ptr<T[]>` and `weak_from_this`.

### C++11
```cpp
// C++11: unique_ptr, shared_ptr, weak_ptr (parent/child without a cycle)
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct Node {
    std::string name;
    std::weak_ptr<Node> parent;                       // weak: avoids ownership cycle
    std::vector<std::shared_ptr<Node>> children;

    explicit Node(std::string n) : name(std::move(n)) { std::cout << "create " << name << "\n"; }
    ~Node() { std::cout << "destroy " << name << "\n"; }
};

int main() {
    std::unique_ptr<Node> u(new Node("unique"));
    auto parent = std::make_shared<Node>("parent");
    {
        auto child = std::make_shared<Node>("child");
        child->parent = parent;                       // weak reference, count unchanged
        parent->children.push_back(child);            // shared ownership
        std::cout << "parent use_count = " << parent.use_count() << "\n";
        std::cout << "child use_count = " << child.use_count() << "\n";
    }
    std::cout << "child's parent: " << parent->children[0]->parent.lock()->name << "\n";
    std::cout << "end of main\n";
    return 0;
}
```
Output:
```text
create unique
create parent
create child
parent use_count = 1
child use_count = 2
child's parent: parent
end of main
destroy parent
destroy child
destroy unique
```

### C++14
```cpp
// C++14: make_unique, custom deleter, unique_ptr -> shared_ptr conversion
#include <iostream>
#include <memory>

struct Widget {
    int id;
    explicit Widget(int i) : id(i) { std::cout << "Widget " << id << " created\n"; }
    ~Widget() { std::cout << "Widget " << id << " destroyed\n"; }
};

int main() {
    auto p = std::make_unique<Widget>(1);

    auto del = [](Widget* w) {
        std::cout << "custom deleter for " << w->id << "\n";
        delete w;
    };
    std::unique_ptr<Widget, decltype(del)> q(new Widget(2), del);

    std::shared_ptr<Widget> s = std::make_unique<Widget>(3);      // unique -> shared
    auto s2 = s;
    std::cout << "s.use_count = " << s.use_count() << "\n";
    s.reset();
    std::cout << "after s.reset, s2.use_count = " << s2.use_count() << "\n";

    std::cout << "end\n";
    return 0;
}
```
Output:
```text
Widget 1 created
Widget 2 created
Widget 3 created
s.use_count = 2
after s.reset, s2.use_count = 1
end
Widget 3 destroyed
custom deleter for 2
Widget 2 destroyed
Widget 1 destroyed
```

### C++17
```cpp
// C++17: shared_ptr<T[]>, enable_shared_from_this, weak_ptr::lock with if-initializer
#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Session : std::enable_shared_from_this<Session> {
    std::string id;
    explicit Session(std::string i) : id(std::move(i)) { std::cout << "Session " << id << " created\n"; }
    ~Session() { std::cout << "Session " << id << " destroyed\n"; }
    std::shared_ptr<Session> getPtr() { return shared_from_this(); }
};

int main() {
    std::shared_ptr<int[]> arr(new int[3]{10, 20, 30});           // C++17: array support
    std::cout << "arr[1] = " << arr[1] << "\n";

    std::weak_ptr<Session> weak;
    {
        auto s = std::make_shared<Session>("S1");
        weak = s;
        auto again = s->getPtr();                                 // same control block
        std::cout << "use_count = " << s.use_count() << "\n";
        if (auto locked = weak.lock(); locked)
            std::cout << "locked " << locked->id << "\n";
    }
    if (auto locked = weak.lock(); !locked)
        std::cout << "session expired\n";
    return 0;
}
```
Output:
```text
arr[1] = 20
Session S1 created
use_count = 2
locked S1
Session S1 destroyed
session expired
```

---

# 6. STL sequence containers

**Key points**
- `vector` is the default choice. `deque` is fast at both ends. `list` and `forward_list` insert and erase in O(1) given an iterator. `array` is fixed size.
- C++11 added `array`, `forward_list` and `emplace_back`.
- C++14 added `std::cbegin` and `std::crbegin`.
- C++17 added CTAD for containers, `emplace_back` returning a reference, and `std::size`, `std::empty` and `std::data`.

### C++11
```cpp
// C++11: vector, array, deque, list, forward_list
#include <array>
#include <deque>
#include <forward_list>
#include <iostream>
#include <list>
#include <string>
#include <vector>

template <typename C>
void print(const char* name, const C& c) {
    std::cout << name << ":";
    for (const auto& x : c) std::cout << ' ' << x;
    std::cout << '\n';
}

int main() {
    std::vector<int> v{3, 1, 2};
    v.push_back(4);
    v.emplace_back(5);

    std::array<int, 3> arr{{7, 8, 9}};

    std::deque<int> dq{2, 3};
    dq.push_front(1);
    dq.push_back(4);

    std::list<std::string> l{"b", "c"};
    l.push_front("a");

    std::forward_list<int> fl{1, 2, 3};
    fl.push_front(0);

    print("vector", v);
    print("array", arr);
    print("deque", dq);
    print("list", l);
    print("forward_list", fl);
    return 0;
}
```
Output:
```text
vector: 3 1 2 4 5
array: 7 8 9
deque: 1 2 3 4
list: a b c
forward_list: 0 1 2 3
```

### C++14
```cpp
// C++14: generic lambda, std::crbegin/crend, erase-remove, list sort/unique
#include <algorithm>
#include <iostream>
#include <iterator>
#include <list>
#include <vector>

int main() {
    auto print = [](const char* label, const auto& c) {           // generic lambda
        std::cout << label << ":";
        for (const auto& x : c) std::cout << ' ' << x;
        std::cout << '\n';
    };

    std::vector<int> v{5, 3, 8, 1, 9, 2};
    print("original", v);

    v.erase(std::remove_if(v.begin(), v.end(), [](int x) { return x % 2 == 0; }), v.end());
    print("after erase evens", v);

    v.insert(v.begin() + 1, 100);
    print("after insert", v);

    std::sort(v.begin(), v.end(), [](auto a, auto b) { return a > b; });
    print("sorted desc", v);

    std::vector<int> rev(std::crbegin(v), std::crend(v));         // C++14 non-member
    print("reversed", rev);

    std::list<int> l{4, 1, 4, 2, 2, 3};
    l.sort();
    l.unique();
    print("list sorted unique", l);
    return 0;
}
```
Output:
```text
original: 5 3 8 1 9 2
after erase evens: 5 3 1 9
after insert: 5 100 3 1 9
sorted desc: 100 9 5 3 1
reversed: 1 3 5 9 100
list sorted unique: 1 2 3 4
```

### C++17
```cpp
// C++17: CTAD, emplace_back returns reference, std::size/empty, structured bindings, if-init
#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::vector v{10, 20, 30};                       // CTAD -> vector<int>
    std::array arr{1.5, 2.5, 3.5};                   // CTAD -> array<double, 3>

    auto& ref = v.emplace_back(40);                  // returns reference to new element
    ref += 1;

    std::cout << "v:";
    for (int x : v) std::cout << ' ' << x;
    std::cout << '\n';

    double sum = 0;
    for (double d : arr) sum += d;
    std::cout << "arr sum: " << sum << "\n";

    std::vector<std::pair<std::string, int>> scores{{"Alice", 90}, {"Bob", 85}};
    for (const auto& [name, score] : scores)         // structured bindings
        std::cout << name << ": " << score << "\n";

    std::cout << std::boolalpha << "size(v) = " << std::size(v)
              << ", empty = " << std::empty(v) << "\n";

    if (auto it = std::find(v.begin(), v.end(), 20); it != v.end())
        std::cout << "found 20 at index " << std::distance(v.begin(), it) << "\n";
    return 0;
}
```
Output:
```text
v: 10 20 30 41
arr sum: 7.5
Alice: 90
Bob: 85
size(v) = 4, empty = false
found 20 at index 1
```

---

# 7. STL associative containers

**Key points**
- `map`, `set`, `multimap` and `multiset` are ordered, usually red-black trees, with O(log n) operations.
- `unordered_*` containers are hash-based, with O(1) average operations and no ordering.
- C++14 adds transparent comparators (`std::less<>`) for heterogeneous lookup.
- C++17 adds `try_emplace`, `insert_or_assign`, node handles (`extract` and `merge`) and structured bindings.

### C++11
```cpp
// C++11: map, set, unordered_map, emplace, find
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    std::map<std::string, int> ages{{"Charlie", 35}, {"Alice", 30}, {"Bob", 25}};
    ages["Dave"] = 40;
    ages.emplace("Eve", 28);
    for (const auto& p : ages)                       // sorted by key
        std::cout << p.first << "=" << p.second << "\n";

    std::set<int> s{5, 1, 3, 3, 1};                  // duplicates removed, sorted
    std::cout << "set:";
    for (int x : s) std::cout << ' ' << x;
    std::cout << '\n';

    std::vector<std::string> words{"apple", "banana", "apple", "cherry", "banana", "apple"};
    std::unordered_map<std::string, int> freq;
    for (const auto& w : words) ++freq[w];
    std::cout << "apple: " << freq.at("apple") << "\n";
    std::cout << "banana: " << freq.at("banana") << "\n";
    std::cout << "cherry: " << freq.at("cherry") << "\n";

    if (ages.find("Zed") == ages.end())
        std::cout << "Zed not found\n";
    return 0;
}
```
Output:
```text
Alice=30
Bob=25
Charlie=35
Dave=40
Eve=28
set: 1 3 5
apple: 3
banana: 2
cherry: 1
Zed not found
```

### C++14
```cpp
// C++14: transparent comparator (std::less<>), lower/upper_bound, multiset equal_range
#include <iostream>
#include <iterator>
#include <map>
#include <set>
#include <string>

int main() {
    std::map<std::string, int, std::less<>> m{{"apple", 1}, {"banana", 2}, {"cherry", 3}};

    auto it = m.find("banana");                      // const char* lookup: no temporary std::string
    if (it != m.end())
        std::cout << it->first << " -> " << it->second << "\n";

    std::cout << "lower_bound(\"b\") = " << m.lower_bound("b")->first << "\n";
    std::cout << "upper_bound(\"banana\") = " << m.upper_bound("banana")->first << "\n";

    std::multiset<int> ms{1, 2, 2, 3, 3, 3};
    std::cout << "count(3) = " << ms.count(3) << "\n";
    auto range = ms.equal_range(2);
    std::cout << "equal_range(2) size = " << std::distance(range.first, range.second) << "\n";
    return 0;
}
```
Output:
```text
banana -> 2
lower_bound("b") = banana
upper_bound("banana") = cherry
count(3) = 3
equal_range(2) size = 2
```

### C++17
```cpp
// C++17: try_emplace, insert_or_assign, structured bindings, extract/merge, if-init
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>

int main() {
    std::map<std::string, int> stock;
    stock.try_emplace("apple", 10);
    stock.try_emplace("apple", 99);                  // ignored: key exists

    auto [it1, inserted1] = stock.insert_or_assign("banana", 5);
    std::cout << std::boolalpha << "inserted banana: " << inserted1 << "\n";
    auto [it2, inserted2] = stock.insert_or_assign("banana", 7);   // overwrites
    std::cout << "assigned banana: " << !inserted2 << "\n";

    if (auto f = stock.find("apple"); f != stock.end())
        std::cout << "found apple: " << f->second << "\n";

    auto nh = stock.extract("apple");                // detach node (no copy/realloc)
    nh.key() = "green_apple";                        // keys can be changed in a node handle
    stock.insert(std::move(nh));

    std::cout << "after rename:\n";
    for (const auto& [k, v] : stock)
        std::cout << "  " << k << " = " << v << "\n";

    std::set<int> a{1, 2, 3}, b{3, 4, 5};
    a.merge(b);                                      // moves non-duplicates from b into a
    std::cout << "merged a:";
    for (int x : a) std::cout << ' ' << x;
    std::cout << "\nb left:";
    for (int x : b) std::cout << ' ' << x;
    std::cout << '\n';
    return 0;
}
```
Output:
```text
inserted banana: true
assigned banana: true
found apple: 10
after rename:
  banana = 7
  green_apple = 10
merged a: 1 2 3 4 5
b left: 3
```

---

# 8. STL algorithms and iterators

**Key points**
- Algorithms work on iterator ranges `[first, last)`, so they are independent of the container.
- Back-inserters and reverse iterators adapt how an algorithm reads or writes.
- C++11 added `all_of`, `any_of`, `none_of`, `copy_if`, `iota` and `minmax_element`.
- C++14 added `make_reverse_iterator`, 4-iterator `equal` and `mismatch`, and generic lambdas.
- C++17 added `reduce`, `transform_reduce`, `inclusive_scan`, `clamp`, `gcd`, `lcm` and `for_each_n`.

### C++11
```cpp
// C++11: common algorithms with lambdas
#include <algorithm>
#include <iostream>
#include <iterator>
#include <numeric>
#include <vector>

template <typename C>
void print(const char* label, const C& c) {
    std::cout << label << ":";
    for (const auto& x : c) std::cout << ' ' << x;
    std::cout << '\n';
}

int main() {
    std::vector<int> v{5, 2, 8, 1, 9, 3};

    std::sort(v.begin(), v.end(), [](int a, int b) { return a < b; });
    print("sorted", v);

    auto it = std::find_if(v.begin(), v.end(), [](int x) { return x > 5; });
    std::cout << "first > 5: " << *it << "\n";

    auto evens = std::count_if(v.begin(), v.end(), [](int x) { return x % 2 == 0; });
    std::cout << "even count: " << evens << "\n";
    std::cout << "sum: " << std::accumulate(v.begin(), v.end(), 0) << "\n";

    std::vector<int> sq;
    std::transform(v.begin(), v.end(), std::back_inserter(sq), [](int x) { return x * x; });
    print("squares", sq);

    std::vector<int> odds;
    std::copy_if(v.begin(), v.end(), std::back_inserter(odds), [](int x) { return x % 2 != 0; });
    print("odds", odds);

    std::cout << std::boolalpha
              << "all > 0: "  << std::all_of(v.begin(), v.end(), [](int x) { return x > 0; }) << "\n"
              << "any > 8: "  << std::any_of(v.begin(), v.end(), [](int x) { return x > 8; }) << "\n"
              << "none < 0: " << std::none_of(v.begin(), v.end(), [](int x) { return x < 0; }) << "\n";

    auto mm = std::minmax_element(v.begin(), v.end());
    std::cout << "min=" << *mm.first << " max=" << *mm.second << "\n";

    std::vector<int> seq(5);
    std::iota(seq.begin(), seq.end(), 1);
    print("iota", seq);
    return 0;
}
```
Output:
```text
sorted: 1 2 3 5 8 9
first > 5: 8
even count: 2
sum: 28
squares: 1 4 9 25 64 81
odds: 1 3 5 9
all > 0: true
any > 8: true
none < 0: true
min=1 max=9
iota: 1 2 3 4 5
```

### C++14
```cpp
// C++14: generic lambdas, init-capture, make_reverse_iterator, 4-iterator equal
#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
    auto print = [](const char* label, const auto& c) {
        std::cout << label << ":";
        for (const auto& x : c) std::cout << ' ' << x;
        std::cout << '\n';
    };

    std::vector<int> v{1, 2, 3, 4, 5};

    std::vector<int> squares;
    std::transform(v.begin(), v.end(), std::back_inserter(squares),
                   [](auto x) { return x * x; });                           // generic lambda
    print("squares", squares);

    std::vector<int> rev(std::make_reverse_iterator(v.end()),
                         std::make_reverse_iterator(v.begin()));
    print("reversed", rev);

    std::vector<int> tripled;
    std::transform(v.begin(), v.end(), std::back_inserter(tripled),
                   [factor = 3](auto x) { return x * factor; });            // init-capture
    print("times 3", tripled);

    std::vector<int> a{1, 2, 3}, b{1, 2, 3, 4};
    std::cout << std::boolalpha
              << "equal(a, b): " << std::equal(a.begin(), a.end(), b.begin(), b.end()) << "\n"
              << "equal(a, b first 3): "
              << std::equal(a.begin(), a.end(), b.begin(), b.begin() + 3) << "\n";   // 4-iterator form
    return 0;
}
```
Output:
```text
squares: 1 4 9 16 25
reversed: 5 4 3 2 1
times 3: 3 6 9 12 15
equal(a, b): false
equal(a, b first 3): true
```

### C++17
```cpp
// C++17: reduce, transform_reduce, inclusive_scan, clamp, gcd/lcm, for_each_n
#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::vector<int> v(10);
    std::iota(v.begin(), v.end(), 1);                              // 1..10

    std::cout << "reduce: " << std::reduce(v.begin(), v.end()) << "\n";

    int sumSquares = std::transform_reduce(v.begin(), v.end(), 0, std::plus<>(),
                                           [](int x) { return x * x; });
    std::cout << "sum of squares: " << sumSquares << "\n";

    std::vector<int> prefix(v.size());
    std::inclusive_scan(v.begin(), v.end(), prefix.begin());
    std::cout << "inclusive_scan:";
    for (int x : prefix) std::cout << ' ' << x;
    std::cout << '\n';

    std::cout << "clamp(15, 0, 10) = " << std::clamp(15, 0, 10) << "\n";
    std::cout << "clamp(-5, 0, 10) = " << std::clamp(-5, 0, 10) << "\n";
    std::cout << "gcd(12, 18) = " << std::gcd(12, 18) << ", lcm(4, 6) = " << std::lcm(4, 6) << "\n";

    std::cout << "for_each_n:";
    std::for_each_n(v.begin(), 3, [](int x) { std::cout << ' ' << x * 10; });
    std::cout << '\n';
    return 0;
}
```
Output:
```text
reduce: 55
sum of squares: 385
inclusive_scan: 1 3 6 10 15 21 28 36 45 55
clamp(15, 0, 10) = 10
clamp(-5, 0, 10) = 0
gcd(12, 18) = 6, lcm(4, 6) = 12
for_each_n: 10 20 30
```

---

# 9. Lambdas and callable objects

**Key points**
- Callable types are function pointers, functors (classes with `operator()`), lambdas, `std::function` and `std::bind`.
- Capture modes are `[=]` (copy), `[&]` (reference), `[x]` and `[&x]`.
- C++14 adds generic lambdas, init-capture (including move capture) and return-type deduction.
- C++17 adds `constexpr` lambdas, `[*this]`, `std::invoke`, `std::apply` and `std::not_fn`.

### C++11
```cpp
// C++11: lambda captures, mutable, functor, function pointer, std::function, std::bind
#include <functional>
#include <iostream>

int add(int a, int b) { return a + b; }

struct Multiplier {                                  // functor
    int factor;
    int operator()(int x) const { return x * factor; }
};

int main() {
    auto sq = [](int x) { return x * x; };
    std::cout << "square(5) = " << sq(5) << "\n";

    int base = 10;
    auto addBase = [base](int x) { return x + base; };               // capture by copy
    std::cout << "addBase(5) = " << addBase(5) << "\n";

    int counter = 0;
    auto inc = [&counter]() { ++counter; };                          // capture by reference
    inc();
    inc();
    std::cout << "counter = " << counter << "\n";

    auto mut = [base]() mutable { base += 5; return base; };         // modifies its own copy
    int m1 = mut();
    int m2 = mut();
    std::cout << "mutable: " << m1 << ", " << m2 << ", base still " << base << "\n";

    std::function<int(int, int)> op = add;                           // function pointer
    std::cout << "add(3,4) = " << op(3, 4) << "\n";
    op = [](int a, int b) { return a * b; };                         // same type holds a lambda
    std::cout << "lambda mul(3,4) = " << op(3, 4) << "\n";

    Multiplier triple{3};
    std::cout << "functor triple(7) = " << triple(7) << "\n";

    auto bound = std::bind(add, 100, std::placeholders::_1);
    std::cout << "bind add(100,5) = " << bound(5) << "\n";
    return 0;
}
```
Output:
```text
square(5) = 25
addBase(5) = 15
counter = 2
mutable: 15, 20, base still 10
add(3,4) = 7
lambda mul(3,4) = 12
functor triple(7) = 21
bind add(100,5) = 105
```

### C++14
```cpp
// C++14: generic lambdas, init-capture, move-capture, recursion, lambda factories
#include <iostream>
#include <memory>
#include <string>

int main() {
    auto add = [](auto a, auto b) { return a + b; };                 // generic lambda
    std::cout << "add(1, 2) = " << add(1, 2) << "\n";
    std::cout << "add(1.5, 2.25) = " << add(1.5, 2.25) << "\n";
    std::cout << "add(string, string) = "
              << add(std::string("Hello, "), std::string("C++14")) << "\n";

    auto counter = [count = 0]() mutable { return ++count; };        // init-capture
    int c1 = counter();
    int c2 = counter();
    int c3 = counter();
    std::cout << "counter: " << c1 << " " << c2 << " " << c3 << "\n";

    auto p = std::make_unique<int>(42);
    auto owner = [ptr = std::move(p)]() { return *ptr; };            // move-capture
    std::cout << "owner() = " << owner() << ", p is " << (p ? "valid" : "null") << "\n";

    auto fact = [](auto self, int n) -> int { return n <= 1 ? 1 : n * self(self, n - 1); };
    std::cout << "factorial(5) = " << fact(fact, 5) << "\n";         // recursive lambda

    auto makeAdder = [](int n) { return [n](int x) { return x + n; }; };
    std::cout << "makeAdder(10)(5) = " << makeAdder(10)(5) << "\n";
    return 0;
}
```
Output:
```text
add(1, 2) = 3
add(1.5, 2.25) = 3.75
add(string, string) = Hello, C++14
counter: 1 2 3
owner() = 42, p is null
factorial(5) = 120
makeAdder(10)(5) = 15
```

### C++17
```cpp
// C++17: constexpr lambda, [*this], std::invoke, std::apply, std::not_fn, overloaded visitor
#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <tuple>
#include <variant>
#include <vector>

template <class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template <class... Ts> overloaded(Ts...) -> overloaded<Ts...>;       // deduction guide

struct Counter {
    int value = 0;
    auto makeIncrementer() { return [*this]() mutable { return ++value; }; }   // copy of *this
};

struct Greeter {
    std::string name;
    std::string greet(const std::string& g) const { return g + ", " + name; }
};

int main() {
    constexpr auto square = [](int x) { return x * x; };             // implicitly constexpr
    static_assert(square(6) == 36);
    std::cout << "square(6) = " << square(6) << "\n";

    Counter c;
    auto inc = c.makeIncrementer();
    int i1 = inc();
    int i2 = inc();
    std::cout << "inc: " << i1 << ", " << i2 << ", original value = " << c.value << "\n";

    Greeter gr{"Alice"};
    std::cout << "invoke: " << std::invoke(&Greeter::greet, gr, "Hello") << "\n";

    auto t = std::make_tuple(3, 4);
    std::cout << "apply: " << std::apply([](int a, int b) { return a * b; }, t) << "\n";

    auto isEven = [](int x) { return x % 2 == 0; };
    std::vector<int> v{1, 2, 3, 4, 5, 6};
    std::cout << "odd count = " << std::count_if(v.begin(), v.end(), std::not_fn(isEven)) << "\n";

    std::vector<std::variant<int, double, std::string>> items{42, 3.14, std::string("hi")};
    for (const auto& item : items) {
        std::visit(overloaded{
            [](int i)                { std::cout << "int: " << i << "\n"; },
            [](double d)             { std::cout << "double: " << d << "\n"; },
            [](const std::string& s) { std::cout << "string: " << s << "\n"; }
        }, item);
    }
    return 0;
}
```
Output:
```text
square(6) = 36
inc: 1, 2, original value = 0
invoke: Hello, Alice
apply: 12
odd count = 3
int: 42
double: 3.14
string: hi
```

---

# 10. Modern syntax and initialization

**Key points**
- C++11 added `auto`, range-`for`, brace initialization (which rejects narrowing), `nullptr`, `enum class`, `constexpr`, `using` aliases and `initializer_list`.
- C++14 added binary literals, digit separators, variable templates, relaxed `constexpr`, `decltype(auto)` and the `""s` literals.
- C++17 added structured bindings, `if constexpr`, fold expressions, `std::optional`, `std::string_view`, nested namespaces, inline variables and CTAD.

### C++11
```cpp
// C++11: auto, brace init, nullptr, enum class, constexpr, initializer_list, using, static_assert
#include <initializer_list>
#include <iostream>
#include <map>
#include <string>
#include <vector>

enum class Color { Red, Green, Blue };
using StrMap = std::map<std::string, int>;                           // alias declaration

constexpr int square(int x) { return x * x; }

struct Point { int x; int y; };

class Bag {
public:
    Bag(std::initializer_list<int> list) : items_(list) {}
    std::size_t size() const { return items_.size(); }
private:
    std::vector<int> items_;
};

int main() {
    int a{5};
    double d{3.14};
    // int bad{3.5};                 // error: narrowing conversion is rejected by braces
    std::vector<int> v{1, 2, 3};
    Point p{1, 2};
    StrMap m{{"one", 1}, {"two", 2}};
    auto s = std::string("auto deduces std::string");
    int* ptr = nullptr;              // type-safe null pointer
    Color c = Color::Green;
    constexpr int sq = square(4);
    static_assert(sq == 16, "compile-time check");
    Bag bag{1, 2, 3, 4};

    std::cout << "a=" << a << ", d=" << d << "\n";
    std::cout << "v:";
    for (auto n : v) std::cout << ' ' << n;
    std::cout << "\n";
    std::cout << "p=(" << p.x << ", " << p.y << ")\n";
    std::cout << "m[two]=" << m["two"] << "\n";
    std::cout << "s=" << s << "\n";
    std::cout << "ptr is " << (ptr == nullptr ? "null" : "not null") << "\n";
    std::cout << "color = " << static_cast<int>(c) << "\n";
    std::cout << "square(4) = " << sq << "\n";
    std::cout << "bag size = " << bag.size() << "\n";
    return 0;
}
```
Output:
```text
a=5, d=3.14
v: 1 2 3
p=(1, 2)
m[two]=2
s=auto deduces std::string
ptr is null
color = 1
square(4) = 16
bag size = 4
```

### C++14
```cpp
// C++14: binary literals, digit separators, variable template, relaxed constexpr, auto return, ""s
#include <iostream>
#include <memory>
#include <string>

template <typename T>
constexpr T pi = T(3.1415926535897932385);                           // variable template

constexpr int factorial(int n) {                                     // loops allowed in constexpr
    int r = 1;
    for (int i = 2; i <= n; ++i) r *= i;
    return r;
}

auto add(int a, int b) { return a + b; }                             // return type deduced

int main() {
    using namespace std::string_literals;

    int bin = 0b1010;                                                // binary literal
    int million = 1'000'000;                                         // digit separator
    auto s = "hello"s;                                               // std::string literal
    constexpr int f5 = factorial(5);
    auto twice = [](auto x) { return x * 2; };
    auto up = std::make_unique<int>(7);

    std::cout << "bin = " << bin << "\n";
    std::cout << "million = " << million << "\n";
    std::cout << "s = " << s << " (size " << s.size() << ")\n";
    std::cout << "factorial(5) = " << f5 << "\n";
    std::cout << "add(2, 3) = " << add(2, 3) << "\n";
    std::cout << "pi<double> = " << pi<double> << "\n";
    std::cout << "circle area (r=2) = " << pi<double> * 2 * 2 << "\n";
    std::cout << "twice(21) = " << twice(21) << ", twice(1.5) = " << twice(1.5) << "\n";
    std::cout << "make_unique = " << *up << "\n";
    return 0;
}
```
Output:
```text
bin = 10
million = 1000000
s = hello (size 5)
factorial(5) = 120
add(2, 3) = 5
pi<double> = 3.14159
circle area (r=2) = 12.5664
twice(21) = 42, twice(1.5) = 3
make_unique = 7
```

### C++17
```cpp
// C++17: nested namespace, inline constexpr, fold expression, if constexpr,
//        structured bindings, optional, string_view, CTAD, if-initializer
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace app::util {                                                // nested namespace
    inline constexpr int kVersion = 17;                              // inline variable
}

template <typename... Args>
auto sum(Args... args) { return (args + ...); }                      // fold expression

template <typename T>
constexpr std::string_view kind(const T&) {
    if constexpr (std::is_integral_v<T>)            return "integer";
    else if constexpr (std::is_floating_point_v<T>) return "floating";
    else                                            return "other";
}

std::optional<int> safeDivide(int a, int b) {
    if (b == 0) return std::nullopt;
    return a / b;
}

int main() {
    std::cout << "version = " << app::util::kVersion << "\n";
    std::cout << "sum(1,2,3,4) = " << sum(1, 2, 3, 4) << "\n";
    std::cout << "sum(1.5,2.5) = " << sum(1.5, 2.5) << "\n";

    std::cout << "kind(42) = " << kind(42) << "\n";
    std::cout << "kind(3.14) = " << kind(3.14) << "\n";
    std::cout << "kind(string) = " << kind(std::string("x")) << "\n";

    auto [name, age] = std::make_pair(std::string("Alice"), 30);     // structured bindings
    std::cout << name << " is " << age << "\n";

    if (auto r = safeDivide(10, 2); r)                               // if with initializer
        std::cout << "10/2 = " << *r << "\n";
    if (auto r = safeDivide(1, 0); !r)
        std::cout << "1/0 = no value\n";

    std::string_view sv = "hello world";                             // non-owning view
    std::cout << "view: " << sv.substr(0, 5) << "\n";

    std::pair p{1, 2.5};                                             // CTAD
    std::vector nums{1, 2, 3};                                       // CTAD
    std::cout << "CTAD pair: " << p.first << ", " << p.second
              << " | vector size " << nums.size() << "\n";
    return 0;
}
```
Output:
```text
version = 17
sum(1,2,3,4) = 10
sum(1.5,2.5) = 4
kind(42) = integer
kind(3.14) = floating
kind(string) = other
Alice is 30
10/2 = 5
1/0 = no value
view: hello
CTAD pair: 1, 2.5 | vector size 3
```
