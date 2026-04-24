#include <iostream>

void min_costs(unsigned n, unsigned arr[], unsigned cost[], unsigned next[]){
    unsigned M=0;
    for (unsigned i=1; i<11 and i<=n;++i){
        unsigned check;
        if (arr[n-i] == 0){
            if (n!=i){
                min_costs(n-i,arr,cost, next);   
            }
        }
        check = arr[n-i] + cost[i-1];
        if (M < check){
            M = check;
            next[n] = (n-i);
        }
    }
    arr[n] = M;
}


int main(){
    unsigned cost[10] = {1,5,8,9,10,17,17,20,24,30};
    unsigned n;
    std::cin>>n;
    unsigned* arr = new unsigned[n+1]();
    unsigned* next = new unsigned[n+1]();
    min_costs(n, arr, cost, next);
    unsigned current = n;
    while(next[current] != 0){
        std::cout<< current- next[current]<<" ";
        current = next[current];
    }
    std::cout<<current<<std::endl;
    delete[] arr;
}