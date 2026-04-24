#include <iostream>
#include <math.h>

int main(){
    int a,b;
    std::cin>>a>>b;
    int d=1;
    int M = std::min(a,b);
    for (int i=2; i <= M; i++){
        if ((a/i)*i == a and (b/i)*i == b){
            d = i;
        }
    }
    std::cout<<d<<std::endl;
}