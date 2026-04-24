#include <stdio.h>
#include <omp.h>

static int number;
#pragma omp threadprivate(number)

int main(){
    int cores = omp_get_num_procs();
    printf("Quantity of cores = %d\n", cores);
#pragma omp parallel num_threads(6)
    {
        number =  omp_get_thread_num();
        int threads = omp_get_num_threads();
        printf("Hello OMP! My number = %d, total quantity: %d \n", number, threads);
    }
    printf("Hello again OMP! My number = %d, total quantity: %d \n", number, omp_get_num_threads());
    return 0;
}