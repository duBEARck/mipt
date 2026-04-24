#include <iostream>

int Fac(int n){
    if (n == 1){
        return 1;
    }else{
        if (n != 0){
            return n*Fac(n-1);
        }else{
            return 1;
        }
    }
}

int main(){
    int n;
    std::cin>>n;
    std::cout<<Fac(n)<<std::endl;
}