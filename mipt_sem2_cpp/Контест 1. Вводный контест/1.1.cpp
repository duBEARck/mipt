#include <iostream>

int main(){
    int Y;
    std::cin >> Y;
    if ( (Y/4)*4 == Y){
        if ( (Y/100)*100 == Y and  (Y/400)*400 != Y){
            std::cout<<"NO"<<std::endl;
        }else{
            std::cout<<"YES"<<std::endl;
        }
    }else{
        std::cout<<"NO"<<std::endl;
    }
}