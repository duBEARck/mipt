#include <iostream>

class Base{
public:
    int b;
    void foo() {std::cout<<__PRETTY_FUNCTION__ << std::endl;}
};

class Derived: public Base{ //по умолчанию private Base
public:
    int d;
    void foo() {std::cout<<__PRETTY_FUNCTION__ << std::endl;}
};

//int main() {
//    Derived d;
//    d.b; //выводит ошибку, если наследование private
//}

class F final {}; //нельзя наследоваться <- просто для оптимизации и простоты понимания


void foo (Base& b){
    //замеч: так можно вызвать все дочерние классы и поменять что-то в их Base
}

void call_foo(Derived& b) {b.foo();}
//void call_foo(Base& b) {b.foo();} //компилятор не знает, кого вызывать (перегруженная функция)
void call_foo(Base b) {b.foo();}

int main(){
    Derived d;
    Base& b = d;
    call_foo(d);
    call_foo(b);
}