#include <iostream>

#define N 10

void mergeArrays(int (&lhs)[N], int (&rhs)[N], int (&res)[2 * N]){
    for (int i = 0; i<N; i++){
        res[i] = lhs[i];
    }
    for (int i = 0; i<N; i++){
        res[N+i] = rhs[i];
    }
}

void printArray(int (&res)[2*N]){
    for (int i=0; i<2*N-1; i++){
        std::cout<<res[i]<<" ";
    }
    std::cout<<res[2*N-1] <<std::endl;
}

int main(){
    int lhs[N];
    for (int i=0; i < N; i++){
        int a;
        std::cin >> a;
        lhs[i] = a;
    }
    int rhs[N];
    for (int i=0; i < N; i++){
        int a;
        std::cin >> a;
        rhs[i] = a;
    }
    int res[2*N];
    mergeArrays(lhs, rhs, res);
    printArray(res);
}

