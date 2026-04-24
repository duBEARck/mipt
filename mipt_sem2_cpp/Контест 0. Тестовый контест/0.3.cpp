#include <iostream>

int main(){
    int n;
    int f=1;
    std::cin>>n;
    for (int i = 2; i <= n; i++){
        f = f*i;
    }
    std::cout<<f<<std::endl;
}