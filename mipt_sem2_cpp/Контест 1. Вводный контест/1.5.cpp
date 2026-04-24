#include <iostream>

int Fib(int n){
    if (n == 1 or n == 0){
        return 1;
    }else{
        return Fib(n-1) + Fib(n-2);
    }
}

int main(){
    int n;
    std::cin >> n;
    std::cout << Fib(n) << std::endl;
}