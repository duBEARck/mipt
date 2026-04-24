#include <stdio.h>
#include <omp.h>
#include <fstream>
#include <cmath>

int main(){
    int cores = omp_get_num_procs();
    int N;

    std::ifstream file("N.dat");
    file >> N;

    double S = 0;
    double h = 2.0/N;
    int base = N/cores;

#pragma omp parallel num_threads(cores) reduction(+:S)
{
    int number =  omp_get_thread_num();
        
    int start; int final;
    start = number*base;
    if (number != cores - 1){
        final = base;
    }else{
        final = base + N % cores;
    }
    double f_0 = sqrt(4 - (h*start)*(h*start));
    double f_1 = sqrt(4 - (h*(start+1)*h*(start+1)));
    int i = 1;

    while(i <= final){
        S += h * 0.5 * (f_0 + f_1);
        f_0 = f_1;
        if (i == final){
            break;
        }
        i++;
        f_1 = sqrt(4 - (h*(start+i))*(h*(start+i)));
    }
}
    printf("Pi = %f\n", S);
}
