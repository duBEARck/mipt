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

#pragma omp parallel for num_threads(cores) reduction(+:S)
    for (int i=0; i<N; i++){
        double f_0 = sqrt(4 - (h*i)*(h*i));
        double f_1 = sqrt(4 - (h*(i+1))*(h*(i+1)));
        S += h * 0.5 * (f_0 + f_1);
    }
    
    printf("Pi = %f\n", S);
}