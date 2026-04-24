#include <iostream>
#include <math.h>

int main(){
    bool f = true;
    int p;
    std::cin >> p;
    for (int i = 2; i <= sqrt(p); ++i){
        if ( (p/i)*i == p ){
            f = false;
        }
    }
    if (f == true){
        std::cout << "YES" << std::endl;
    }else{
        std::cout << "NO" << std::endl;
    }
}