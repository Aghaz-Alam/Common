#include<iostream>
int Add(int, int);
int main(){
    int a=10;
    int b=20;
    int result = Add(a, b);
    std::cout<<"Result= "<<result<<std::endl;
  return 0;
}
/*
Output: Result= 30
g++ -c main.cpp -o main.o
g++ -c add.cpp -o add.o

g++ main.o add.o -o app

./app
*/