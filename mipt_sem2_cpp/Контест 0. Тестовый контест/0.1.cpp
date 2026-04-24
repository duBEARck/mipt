#include <iostream>
#include <math.h>

int main(){
    int a,b;
    std::cin >> a >>b;
    double c;
    c = a*a + b*b;
    c = sqrt(c);
    std::cout << c << std::endl;
}