#include <iostream>

void variants(unsigned X, unsigned steps[], long unsigned arr[]){
    for(unsigned i =1; i<4 and i<=X; ++i){
        if (arr[X-i] == 0){
            if (X!= i){
                variants(X-i, steps, arr);
            }else{
                arr[X-i] = 1;
            }
        }
        arr[X] += (arr[X-i]);
    }
}

int main(){
    unsigned X;
    std::cin>>X;
    unsigned steps[3] = {1,2,3};
    long unsigned arr[60+1]= {0};
    variants(X, steps, arr);
    std::cout<<arr[X]<<std::endl;;
}