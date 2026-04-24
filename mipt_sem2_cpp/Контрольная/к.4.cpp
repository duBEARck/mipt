#include <iostream>

long long unsigned find_min(long long unsigned arr[2000], unsigned N){
    long long unsigned min = 4294967295;
    for (unsigned i=0; i<N; ++i){
        if (arr[i] > 0 and arr[i] < min){
            min = arr[i];
        }
    }
    return min;
}

void minus_min(long long unsigned (&arr)[2000], unsigned N, long long unsigned min){
    for (unsigned i=0; i<N; ++i){
        if (arr[i] != 0){
            arr[i] -= min;
        }
    }
}

bool check(long long unsigned arr[2000], unsigned N){
    bool checking = true;
    for(unsigned i=0; i<N; ++i){
        if (arr[i] != 0){
            checking = false;
            break;
        }
    }
    return checking;
}


int main(){
    long long unsigned arr[2000]={0};
    unsigned N;
    std::cin>>N;
    for(unsigned i=0; i<N; ++i){
        std::cin>>arr[i];
    }
    unsigned count = 0;
    while (check(arr, N) != true){
        unsigned min = find_min(arr, N);
        minus_min(arr, N, min);
        ++ count;
    }
    std::cout<<count<<std::endl;
}