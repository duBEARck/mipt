#include <utility>
#include <iostream>

template<typename... Args>
void foo(Args&& ...) {
    //ничё не делает
}
struct A {
};


void print(){} //если аргументов 0
template<typename T> //если аргумент 1
void print(T&& arg){
    std::cout<< arg << " ";
}
template<typename T, typename U, typename... Args> //рекурсией сделать : однако проблема, что елси не добавить U, то функция от 1 аргумента и функция от множества перменных, где мы дали ему только 1 аргумент это одно и то же. Поэтому этот случай реализуется только если аргументов минимум 2
void print(T&& first, U&& second, Args&& ... args){
    print(first);
    print(second);
    print(args...);
}

int main(){
    foo();
    foo(1, 3.1415, A{});
    A a;
    foo(a); //тут он по сути принимает A&args
    foo(std::move(a)); // а  тут A&&args
    print(1, 2, 3.14, "a string"); //если сюда вписывать свои классы, то только те, у которых есть оператор вывода
}