#include <stdio.h>
#include <omp.h>

int main() {
    int count = 0;

    int ready[2] = {0,0};
    int turn;

#pragma omp parallel shared(ready, turn) num_threads(2)
{
    int number =  omp_get_thread_num();
    
    for(int j = 0; j < 1000000; j++){
        ready[number] = 1;
        turn = 1- number;

        #pragma omp flush(ready, turn)
        while (ready[1-number] && turn == 1 - number){}

        count++;
        ready[number] = 0;
    }
}
printf("count = %d\n", count);
}