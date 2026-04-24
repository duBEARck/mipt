#include <iostream>

struct Complex {
    int re;
    int im;
};

Complex complexMul(const Complex& lhs, const Complex& rhs){
    Complex hs = {.re = (lhs.re*rhs.re - lhs.im*rhs.im), .im = (lhs.im*rhs.re + lhs.re*rhs.im)};
    return hs;
}

int main(){
    Complex lhs = {.re = 1, .im = 2};
    Complex rhs = {.re = 3, .im = 4};
    Complex hs = complexMul(lhs, rhs);
    std::cout<<hs.re << " " << hs.im <<std::endl;
}