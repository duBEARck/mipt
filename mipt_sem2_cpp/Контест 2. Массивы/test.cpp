#include <iostream>
#include <math.h>


unsigned long long digit_sum(unsigned long long a) {
    int s = 0;
    while (a != 0){
        s += a%10;
        a = a/10;
    }
    return s;
}

unsigned long long redux(unsigned long long a){
    a = digit_sum(a);
    while (a>9){
        a = digit_sum(a); 
    }
    return a;
}

unsigned long long collatz_conjecture_count(unsigned long long a) {
    int n = 0;
    while (a != 1){
        if (a%2 == 0){
            a = a/2;
        }else{
            a = 3*a + 1;
        }
        n += 1;
    }
    return(n);
}

unsigned long long collatz_conjecture_max(unsigned long long a) {
    int k = a;
    while (a != 1){
        if (a%2 == 0){
            a = a/2;
        }else{
            a = 3*a + 1;
            if (a>k){
                k = a;
            }
        }
    }
    return(k);
}

bool is_powerof2(int t) {
    while (t%2 == 0){
        t = t/2;
    }
    if (t != 1){
        return false;
    }else{
        return true;
    }
}

long long int pow(int x, int a){
    long long int A=1;
    for(int _ = 0; _<a; _++){
        A = A * x;
    }
    return A;
}

bool is_square(long long int num) {
    if (num == 1){
        return true;
    }else{
    
    long long int A = 0;
    int i = 1;
    long long int d = (long long int)( num / pow(2,i) );
    while (d != 0){
        d = (long long int)( num/ pow(2,i) );
        if ( (A + d)*(A+d)<=num ){
            A = A + d;
        }else{
        i += 1;
        }
        std::cout<<A<<" "<<i<<std::endl;
    }
    if (A*A == num){
        return true;
    }else{
        return false;
    }
    }
}

unsigned long long integerSqrt(unsigned long long n) {
    if (n == 0 or n == 1) {
        return n;
    }

    unsigned long long low = 1, high = n, result = 0;

    while (low <= high) {
        unsigned long long mid = (low + high) / 2;
        unsigned long long square = mid * mid;

        if (square == n) {
            return mid;
        } else if (square < n) {
            low = mid + 1;
            result = mid;
        } else {
            high = mid - 1;
        }
    }
    
    return result;
}

long long int align(long long int U, int P){
    long long int S = pow(2,P);
    if (U%S ==0){
        return U;
    }else{
        return(((U/S)+1)*S);
    }
}

int count_bits(int n){
    int k = 1;
    while (n!= 1){
        if (n%2 == 1){
            k += 1;
        }
        n = n/2;
    }
    return k;
}


int alignIlii(int U, int P) {
    if (U == 0)
        return 0;
    int two_degree = pow(2, P);
    if (two_degree >= U)
        return two_degree;
    if (U % two_degree == 0)
        return U;
    return (U / two_degree + 1)*two_degree;

}



int minmax_except(int nums[], unsigned size, unsigned i){
    int max = 2147483647;
    for (unsigned j=0; j<size; j++){
        if (nums[i] < nums[j] and nums[j] < max){
            max = nums[j];
        }
    }
    return max;
}

bool check_arithmetic(int nums[], unsigned size) {
    if (size == 1){
        return true;
    }
    unsigned a = 0;
    int d = minmax_except(nums, size, a);
    a += 1;
    while (d == 2147483647){
        d = minmax_except(nums, size, a);
        a += 1;
        if (a==size-1){
            return true;
        }
    }
    d = d - nums[a-1];
    for (unsigned i =a; i<size; i++){
        int c = minmax_except(nums, size, i);
        if (c != 2147483647 and c-nums[i] != d){
            return false;
        }
    }
    return true;
}

int main(){
    int nums[] = {1,7,3,2};
    std::cout<<check_arithmetic(nums, 4)<<std::endl;
}