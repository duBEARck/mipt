#include <iostream>
#include <math.h>

int main(){
    float a,b,c;
    std::cin>> a >> b >> c;
    float D;
    D = b*b - 4*a*c;
    if (a != 0){
        if (D < 0){
            std::cout << std::endl;
        }else{
            if(D == 0){
                std::cout<< ( (-b)/(2*a) ) << std::endl;
            }else{
                D = sqrt(D);
                int x1, x2;
                x1 = ( (-b+D)/(2*a) );
                x2 = ( (-b-D)/(2*a) );
                if (x1 > x2){
                    std::cout << x2 << " " << x1 << std::endl;
                }else{
                    std::cout << x1 << " " << x2 << std::endl;
                }
            }
        }
    }else{
        if (b!= 0){
            std::cout<<((-c)/b) << std::endl;
        }else{
            std::cout<< std::endl;
        }
    }
}