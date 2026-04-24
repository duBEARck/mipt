#include <iostream>

int main(){
    int ch;
    int n = 0;
    std::cin >> ch;
    while (ch != 0){
        if ((ch/2)*2 == ch){
            n += 1;
        }
        std::cin>>ch;
    } 
    std::cout<<n<<std::endl;
}