#include <iostream>
#include <chrono>
#include <thread>


template<typename T>
T max(T a, T b){
    return (a < b? b : a);
}

class A{};

template<unsigned N>
unsigned factorial(){
    return (N * factorial<N-1>() );
}
template<> // без этой штуки говорит, что он превысил максимум рекурсии на 900
unsigned factorial<0>(){
    return 1;
}

template<typename Func>
std::chrono::milliseconds measure_time(Func func, int n){
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    func(n);
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
}
void f1(int n){
    std::this_thread::sleep_for(std::chrono::milliseconds{n});
}
void f2(int n){
    std::this_thread::sleep_for(std::chrono::milliseconds{2*n});
}



int main(){
    max<int>(1,2);
    //max<A>(A{}, A{}); будет ругаться, так как оператор < не определён для этого класса
    max(1,2);
    //max(3, 4.5); <- выводит ошибку

    int n = 5;
    std::cout << factorial<5>() << std::endl;
    std::cout << measure_time(f1, n).count() << " " << measure_time(f2, n).count() << std::endl;
}