#include <iostream>

struct Person{
    unsigned ages;
    bool sex;
    float average;
};

int Sum(int arr[], unsigned size) {
    if (size == 0) {
        return 0;
    }
    return (arr[size - 1] + Sum(arr, size - 1) );
}


int fib_1(unsigned n) {
    if (n <= 1) return n;
    return fib_1(n-1) + fib_1(n-2);
}
int fib_2(unsigned n, unsigned a = 1, unsigned b = 1) {
    if (n == 1){
        return a;
    }
    return fib_2(n - 1, b, a + b);
}


int power_n(int x, unsigned n, int result =1) {
    if (n == 0){
        return result;
    }
    return power_n(x, n-1, result*x);
}
int power_logn(int x, unsigned n, int result=1){
    if (n == 0){
        return result;
    }
    if (n%2 == 0){
        return power_logn(x*x, n/2, result);
    }else{
        return power_logn(x*x, n/2, result*x);
    }
}

int main(){
    int x=5;
    x = 5;
    
}
