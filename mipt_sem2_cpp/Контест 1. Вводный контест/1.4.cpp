#include <iostream>

long long int pow(int x, int a){
    if (a ==1){
        return x;
    }else{
        if (a != 0){
            return x*pow(x, a-1);
        }else{
            return 1;
        }
    }
}

int main(){
    int N;
    int M;
    std::cin >> N >>M;
    std::cout<<pow(N,M)<<std::endl;
}