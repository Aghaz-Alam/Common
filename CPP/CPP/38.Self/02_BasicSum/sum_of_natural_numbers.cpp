#include<iostream>
#include "basic_sum.h"

int main(){
    int n=5;
    std::cout<<fun1(n)<<std::endl;
    std::cout<<fun2(n)<<std::endl;
    std::cout<<fun3(n)<<std::endl;

  return 0;
}
/*
15
15
15



g++ -c main.cpp -o main.o
g++ -c fun_with_simple_loop.cpp -o simple.o
g++ -c fun_with_direct_formula.cpp -o direct.o
g++ -c fun_with_complex_loops.cpp -o complex.o

g++ main.o simple.o direct.o complex.o -o app

./app
*/