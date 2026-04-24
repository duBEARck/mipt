#include <iostream>

struct Base {
    Base(int) {std::cout<< __PRETTY_FUNCTION__ << std::endl;}
    void foo() {std::cout<< __PRETTY_FUNCTION__ << std::endl;}
};

struct D1: virtual Base{
    D1(int): Base(1) {std::cout<< __PRETTY_FUNCTION__ << std::endl;}
};

struct D2: virtual Base{
    D2(int): Base(2) {std::cout<< __PRETTY_FUNCTION__ << std::endl;}
};

struct D3: D1, D2{
    D3(int): Base(5), D1(3), D2(4) {std::cout<< __PRETTY_FUNCTION__ << std::endl;}
};

int main(){
    D3 d(6);
}