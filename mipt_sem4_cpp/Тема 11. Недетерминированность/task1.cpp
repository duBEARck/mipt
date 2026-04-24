#include <stdio.h>
#include <omp.h>
#include <unistd.h>

int main() {
    int meat = 5; //количество мяса
    int flights = 3; //количество оставшихся полётов
    int to_fly = 0; //флажок: надо ли улететь орлице


#pragma omp parallel num_threads(4)
{
    int number =  omp_get_thread_num();
    while(1){
        #pragma omp flush(meat, flights)

        if (meat == 0 && flights == 0){
            break;
        }

        if (number != 0){ //орлята
            int ate = 0; //флажок: съел ли орлёнок мясо (для вывода)
            #pragma omp critical
            {
                if (meat > 0){
                    meat--;
                    ate = 1;
                    printf("Kid eagle number %d ate a meat\n", number);
                }else{
                    to_fly = 1;
                }
            }
            if (ate == 1){
                sleep(1);
            }
        }else{ //орлица
            #pragma omp flush(to_fly)
            if (to_fly && flights > 0){
                #pragma omp critical
                {
                    flights -= 1;
                    printf("Eagle flew away for meat %d times\n", 3 - flights);
                    sleep(3);
                    meat = 5;
                    to_fly = 0;
                }
            }
        }
    }
}

}
