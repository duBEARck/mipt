#include <iostream>
#include <math.h>

int NOD(int a, int b){
    int d=1;
    int M = std::min(a,b);
    for (int i=2; i <= M; i++){
        if ((a/i)*i == a and (b/i)*i == b){
            d = i;
        }
    }
    return d;
}


void Bezu(int a, int b, int arra[2], int arrb[2]){
    int k;
    while (a!= 0 and b!= 0){
        if (std::abs(a) > std::abs(b)){
            k = a/b;
            a = a - b*k;
            arra[0] = arra[0] - arrb[0]*k;
            arra[1] = arra[1] - arrb[1]*k;
        }else{
            k = b/a;
            b = b -a*k;
            arrb[0] = arrb[0] - arra[0]*k;
            arrb[1] = arrb[1] - arra[1]*k;
        }
    }
}
void solve(int a, int b, int c, int& x, int& y){
    int arra[2] = {1, 0};
    int arrb[2] = {0, 1};
    int c1 = NOD(a,b);
    x = 0;
    y = 0;
    if (a != 0 and b!= 0){
        if ((c/c1) *c1 == c){
            if (c1 != 1){
                a = a/c1;
                b = b/c1;
                c = c/c1;
            }
            if (a < 0, b < 0){
                a = -a;
                b = -b;
                c = -c;
            }
            Bezu(a,b,arra,arrb);
            if (a*arra[0] + b*arra[1] == 1){
                x = arra[0] * c;
                y = arra[1] * c;
            }else{
                x = arrb[0] * c;
                y = arrb[1] * c;
            }
        }
    }else{
        if (a == 0 and b != 0){
            if ((c/b) *b == c){
                y = c/b;
            }
        }else{
            if (b == 0 and a!= 0){
                if ((c/a) *a == c){
                    x = c/a;
                }   
            }
        }
    }
}
