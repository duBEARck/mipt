#include <iostream>

int main(){
    long unsigned a[3] = {1,4,9};
    unsigned N;
    std::cin>>N;
    if (N<4){
        std::cout<<a[N-1]<<std::endl;
    }else{
        unsigned count = 3;
        long unsigned swapping;
        while (count != N){
            swapping = a[0];
            a[0] = a[1];
            a[1] = a[2];
            a[2] = 2*a[0]+2*a[1]-swapping;
            ++count;
        }
        std::cout<<a[2]<<std::endl;
    }
}