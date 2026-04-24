#include <iostream>
#include <cmath>

int main(){
    unsigned N;
    std::cin>> N;
    double S = 0;
    double h = 2.0/N;
    double f_0 = 2;
    double f_1 = sqrt(4 - h*h);
    unsigned i = 0;
    while ( i >= 0 ){
        S += h * 0.5 * (f_0 + f_1);
        f_0 = f_1;
        if (i == N-1){
            break;
        }
        i++;
        f_1 = sqrt(4 - (h*(i+1))*(h*(i+1)));
    }
    std::cout<<S<<std::endl;
}