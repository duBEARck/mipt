#include <stdio.h>
#include <omp.h>
#include <unistd.h>

int main() {
    int boarded = 0; //количество людей, уже севших на катер
    int is_ready = 0; //флажок: может ли катер отплывать
    int N = 0; //количество поездок


#pragma omp parallel num_threads(15+1)
{
    int number =  omp_get_thread_num();
    while(1){
        if (number != 0){
            int is_boarded = 0; //флажок: сел ли человек 
            #pragma omp critical
            {
                if (boarded < 5 && is_ready == 0){
                    boarded += 1;
                    printf("Person number %d boarded\n", number);
                    fflush(stdout);
                    is_boarded = 1;
                }
                if(boarded == 5){
                    is_ready = 1;
                }
            }
            if (is_boarded){
                break;
            }
        }else{ //катер
            #pragma omp flush(is_ready)
            if (is_ready && N < 3){
                #pragma omp critical
                {
                    printf("The ship is sailing \n");
                    fflush(stdout);
                    sleep(3);
                    boarded = 0;
                    is_ready = 0;
                    N += 1;
                }
                if (N == 3){
                    break;
                }
            }
        }
    }
}

}