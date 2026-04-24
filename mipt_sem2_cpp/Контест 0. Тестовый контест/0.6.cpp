#include <iostream>
#include <math.h>

int main(){
    int a;
    std::cin>>a;
    int b = a;
    int n=1;
    for (int i = 1; i <= a; i++){
        if (b/10 != 0){
            n += 1;
            b = b/10;
        }else{
            break;
        }
    }
    int p =1;
    int s1,s2,s3,s4;
    for(int i = 0; i < n/2; i++){
        s1 = pow(10, i);
        s2 = pow(10, i+1);
        s3 = pow(10, n-i-1);
        s4 = pow(10, n-i);
        if(  (a/s1) - (a/s2)*10 != (a/s3) - (a/s4)*10){
            p = 0;
            break;
        }
    }
    std::cout<<p<<std::endl;
}