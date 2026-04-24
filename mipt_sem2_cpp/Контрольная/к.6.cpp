#include <iostream>

void check(unsigned *arr, unsigned N){
    unsigned p1;
    unsigned p2=N;
    unsigned p3=N;
    if (N == 1){
        arr[N-1] = 0;
    }else{
        if (arr[N-2] == 0){
            check(arr, N-1);
        }
        p1 = arr[N-2];
        if (N%2 == 0){
            if (arr[N/2 - 1] == 0){
                check(arr, N/2);
            }
            p2 = arr[N/2 -1];
        }
        if (N%3 == 0){
            if (arr[N/3 - 1] == 0){
                check(arr, N/3);
            }
            p3 = arr[N/3 -1];
        }
        arr[N-1] = std::min(std::min(p1,p2), p3)+1;
    }
}


int main(){
    unsigned N;
    std::cin>>N;
    unsigned* arr = new unsigned[N]();
    check(arr, N);
    std::cout<<arr[N-1]<<std::endl;
    delete[] arr;
}