#include <iostream>

int main(){
    int a;
    std::cin >> a;
    int b =1;
    while (b<a){
        b = b*2;
    }
    if (b != a){
        std::cout<<"NO"<<std::endl;
    }else{
        std::cout<<"YES"<< std::endl;
    }
}