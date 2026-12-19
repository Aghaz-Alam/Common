#include<iostream>
#include<memory>
#include<string>
using namespace std;
class Engine{
    string type;
    public:
      Engine(string t): type(t){cout << "Engine Created: " << type << endl;}
      ~Engine(){cout << "Engine Destroyed: " << type << endl;}
};
class Car{
    unique_ptr<Engine> engine;   //compostion
   public:
    Car(string type) : engine(make_unique<Engine>(type)) {cout << "Car Created" << endl;}
    ~Car(){cout << "Car Destroyed" << endl;}
};
int main(){
    unique_ptr<Car> p=make_unique<Car>("Petrol");
    unique_ptr<Car> p1=std::move(p);
    cout << "p is empty: " << (p == nullptr) << endl;
    cout << "p1 owns Car: " << (p1 != nullptr) << endl;


    shared_ptr<Car> sptr = make_shared<Car>("Diesel");
    shared_ptr<Car>sptr1=sptr;
    cout<<sptr.use_count()<<endl;
    
    
    weak_ptr<Car> wpt= sptr;

    // Access object using lock()
    shared_ptr<Car> temp = wpt.lock();
    if (temp){
        cout << "Weak pointer successfully accessed Car"<< endl;
    }
    
    cout<<sptr.use_count()<<endl;
    
}
/*

//============================== Agregation =============================================
#include <iostream>
#include <memory>
#include <string>
using namespace std;

class Engine {
    string type;
  public:
    Engine(string t) : type(t) {
        cout << "Engine Created: " << type << endl;
    }
    ~Engine() {
        cout << "Engine Destroyed: " << type << endl;
    }
};
class Car {
    Engine* engine;  // Non-owning pointer (Aggregation)
   public:
    Car(Engine* e) : engine(e) {
        cout << "Car Created" << endl;
    }
    ~Car() {
        cout << "Car Destroyed" << endl;
    }
};
int main() {
    Engine* e = new Engine("Petrol");

    unique_ptr<Car> p = make_unique<Car>(e);
    unique_ptr<Car> p1 = std::move(p);

    cout << "p is empty: " << (p == nullptr) << endl;
    cout << "p1 owns Car: " << (p1 != nullptr) << endl;

    
    Engine* e1 = new Engine("Diesel");

    shared_ptr<Car> sptr = make_shared<Car>(e1);
    shared_ptr<Car> sptr1 = sptr;

    cout << sptr.use_count() << endl;

    weak_ptr<Car> wpt = sptr;

    // Access object using lock()
    shared_ptr<Car> temp = wpt.lock();

    if (temp) {
        cout << "Weak pointer successfully accessed Car" << endl;
    }

    cout << sptr.use_count() << endl;

    delete e;
    delete e1;
}


//======================================= Smart Pointers =======================================
//Raw pointer vs smart pointer
1. Dynamic memory allocation for a single integer
int* b= new int(5);
cout<<*b;
delete b;

//...........................
std::unique_ptr<int> ptr = std::make_unique(5); or 
auto ptr = std::make_unique<int>(5);
cout<<*ptr;


//---------------------------------------
2. Dynamic memory allocation for an array
int* a = new int[5];
for (int i = 0; i < 5; i++){
    a[i] = i + 1;
}
for (int i = 0; i < 5; i++){
    std::cout << b[i] << " "; //1 2 3 4 5
}
delete[] a;

//............................
std::unique_ptr<int[]> ptr = std::make_unique<int[]>(5); or
auto ptr = std::make_unique<int[]>(5);
// Initialize array elements
for (int i = 0; i < 5; i++){
    ptr[i] = i + 1;
}
 // Display array elements
for (int i = 0; i < 5; i++){
    std::cout << ptr[i] << " ";  //1 2 3 4 5
}

//================== Solution To Circular Reference ==================================
class Sample;
class Test{
    public:
      shared_ptr<Sample> s;
    
};
class Sample {
    public:
      weak_ptr<Test> t;
};
int main(){
  shared_ptr<Test> a = make_shared<Test >();
  shared_ptr<Sample> b = make_shared<Sample>();
  
  a->s=b;
  b->t=a;
    
}
//======================== Casting ============================================
//const_cast;
 int a = 10;
 const int* ptr = &a;              // Pointer to const integer
 //*ptr = 20;                      //error: assignment of read-only location ‘* ptr’
 cout<<"ptr= "<<*ptr<<endl;
   
 int* p = const_cast<int*>(ptr);   // Remove const using const_cast
 cout<<"p1= "<<*p<<endl;
 *p = 20;                          // Modify the original non-const variable
 cout<<"p2= "<<*p<<endl;

/////////////////////////////////////////
//static_cast;  
double b = 10.5;
int a = static_cast<int> (b);
cout<<a; //10   Note:The decimal portion is discarded (truncated towards zero).


///////////////////////////////////////////
reinterpret_cast;


///////////////////////////////////////////
//dynamic_cast
#include<iostream>
using namespace std;
class Base{
   public:
     Base(){cout << "Base Constructor" << endl;}
     virtual ~Base() = default;
     virtual void print() = 0;
};
class Derived:public Base{
    public: 
      Derived(){cout << "Derived Constructor" << endl;}
      ~Derived() override{cout << "Derived Destructor" << endl;}
      void print()override{cout<<"Derived fun!";}
};
int main(){
  Base *b = new Derived();  //upcasting 
  b->print();
  

  Derived* d = dynamic_cast<Derived*>(b);  //downcasting    
  if(d){
    cout<<"downcasting is succesfull"<<endl;
    d->print();
  }
  
  delete b;
 return 0;
}

//========================== Mutable ========================================
//Important: mutable is used with non-static data members of a class. 
You cannot use it for an ordinary local or global variable like mutable int a = 10;.

class Test{
    mutable int a = 10;
  public:
    void set() const{
        a++;
        cout << a << endl;
    }
};
int main(){
    const Test t;
    t.set();
    t.set();
    t.set();
  return 0;
}
//Output: 1 2 3


//========================== Shallow and Deep Copy =================================
 
//shallow
int a=10;
int *p;
int* p1 = p;    //shallow copy
       ----------------------
       |    p    |     p1   |
       | 0x100   |    0x100 |
       ---------------------
                 |
                 V
       ------------------------
       | Same memory location |
       |         10           |
       |   Address: 0x100     |
       ------------------------
Both pointers refer to the same memory location. 

//-----------------------------------------------
//deep  
int a = 10;
int* p = &a;
int* p1 = new int(*p);  // Deep copy
*p1 = 20;   


       ---------                ---------
       |   p   |                |  p1   |
       | 0x100 |                | 0x100 |
       ---------                ---------
           |                        |
           V                        V
       -----------              -----------
       | Memory1 |              | Memory2 |
       |   10    |              |    20   |
       -----------              -----------

//======================= Unique Ptr Implementation ===================================
#include <iostream>
#include <memory>
using namespace std;

template<typename T>
class Unique{
   T *p;
  public:
   Unique(): p(nullptr);
   
   explicit Unique(T* ptr) : p(ptr) {}
   
   Unique(const Unique&)=delete;
   Unique& operator=(const Unique&)=delete;
   
   Unique(Unique&& obj) noexcept: p(obj.p){
       obj.p = nullptr;
   }
   
   Unique& operator=(Unique&& obj) noexcept{
       if(this != &obj){
        delete p;

        p = obj.p;
        obj.p = nullptr;
       }  
       return *this;     
   }
   
   T& operator*()const{
       return *p;
   }
   
   T* operator->() const{
       return p;
   }
   
   T* release(){
       T* temp = p;
       p = nullptr;
       return temp;
   }
   
   explicit operator bool() const {
       return p != nullptr;
   }
   
   ~Unique(){
       delete p;
   }
   
};
int main(){
    Unique<int> ptr1(new int(10));

    cout << "ptr1 value: " << *ptr1 << endl;

    // Move constructor
    Unique<int> ptr2(std::move(ptr1));

    cout << "ptr1 is empty: " << (!ptr1) << endl;
    cout << "ptr2 value: " << *ptr2 << endl;
    
    //----------------------------------------
    // Move assignment
    Unique<int> ptr3(new int(30));

    ptr3 = std::move(ptr2);

    cout << "ptr2 is empty: " << (!ptr2) << endl;
    cout << "ptr3 value: " << *ptr3 << endl;

    //----------------------------------------
    // Release ownership
    int* raw = ptr3.release();

    cout << "ptr3 is empty after release: " << (!ptr3) << endl;
    cout << "Released value: " << *raw << endl;

    delete raw;
}
 
 
 
 
//==================================================================
multhreading

thread
mutex  mtx;
manual
mtx.lock();
mtx.unlock();


lock_guard<mutex>

g++ app.cpp -o app


gdb ./app

//========================================================
valgrind 

gtest 
ASSERT
E


stl

list 
class Node{
    
}




std::vector<T> ;



CAN 

4.9   


*/




 
 
 
 
 
 
 
 
 
 
 
 



























