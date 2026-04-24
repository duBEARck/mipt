#include <iostream>

int main(){
    int a, b;
    std::cin>>a>>b;
    int M = std::max(a,b);
    int K = a*b;
    for (int i = M; i <= a*b; i++){
        if ( (i/a)*a == i and (i/b)*b == i){
            K = i;
            break;
        }   
    }
    std::cout<<K<<std::endl;
}