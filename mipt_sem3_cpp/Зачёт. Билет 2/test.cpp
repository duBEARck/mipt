#include <iostream>

void swap(int& a, int& b){
    int c;
    c=std::move(b);
    b=std::move(a);
    a=std::move(c);
}

int main(){
    int a = 5;
    int b = 6;
    swap(a,b);
    std::cout<< b<< " " << a << std::endl;
}