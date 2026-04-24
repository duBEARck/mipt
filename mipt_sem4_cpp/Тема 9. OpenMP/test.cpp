#include <stdio.h>

int main(){
    printf("Sequential part 1\n");
#pragma omp parallel num_threads(2)
    {
        printf("Parallel part\n");
    }
    printf("Sequential part 2\n");
    return 0;
}