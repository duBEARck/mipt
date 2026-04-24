#include <stdio.h>
#include <omp.h>
#include <fstream>

int main(){

#pragma omp parallel 
{
    int number =  omp_get_thread_num();

    #pragma omp single
    {
        printf("Single#1: thread number %d \n", number);
    }

    printf("the working thread: %d \n", number);

    #pragma omp single
    {
        printf("Single#2: thread number %d \n", number);
    }
    
}

#pragma omp parallel 
{
    int number =  omp_get_thread_num();
    #pragma omp sections
    {
        #pragma omp section
        {
            printf("Section#1: thread number %d \n", number);
        }
        #pragma omp section
        {
            printf("Section#2: thread number %d \n", number);
        }
        #pragma omp section
        {
            printf("Section#3: thread number %d \n", number);
        }
        #pragma omp section
        {
            printf("Section#4: thread number %d \n", number);
        }
        #pragma omp section
        {
            printf("Section#5: thread number %d \n", number);
        }
        #pragma omp section
        {
            printf("Section#6: thread number %d \n", number);
        }
    }
    printf("the working thread: %d \n", number);
}

}
