#include <stdio.h>
#include <omp.h>
#include <fstream>
#include <stdlib.h>
#include <cmath>

int main(int argc, char *argv[]){

    int cores = omp_get_num_procs();
    int N;
    int i;
    FILE *ff;
    
    N = atoi(argv[1]);
    if (N == 0) {
	printf("Set N to 1000\n");
	N =1000;
    } else {
	printf("Set N to %d\n", N);
    }
    int length;
    int zone;
    double eps=1.e-6;
    double h, tau;
    double *u, *u_new, *deltas;
    h = 1.0/N;
    tau = 0.5*(h*h);
    N = N+1;

    //массивы
    if((u = (double*)malloc((N)*sizeof(double))) == NULL){
	    printf("Can't allocate memory for u\n");
	    exit(-1);
    }
    if((u_new = (double*)malloc((N)*sizeof(double))) == NULL){
	    printf("Can't allocate memory for u\n");
	    exit(-1);
    }
    //массив с максимумами от каждой нити
    if((deltas = (double*)malloc((cores)*sizeof(double))) == NULL){
	    printf("Can't allocate memory for deltas\n");
	    exit(-1);
    }

    double globalmax = 0;

    int count = 0;
    int flag = 0;

    //вычисления
    u[0] = 1; u[N-1] = 0;
    u_new[0] = 1; u_new[N-1] = 0;
    #pragma omp parallel shared(u, u_new, deltas, count, flag) num_threads(cores)
    {
    int number =  omp_get_thread_num();
    double maxdelta = 0;
    while(1){
        
        #pragma omp for 
        for (int i=1; i<N-1; i++){
            u_new[i] = u[i]+(tau/(h*h))*(u[i-1]-2*u[i]+u[i+1]);
        }

        //нахождение максимума для каждой нити и присваивание в массив deltas
        maxdelta = 0;
        deltas[number] = 0;
        double delta = 0;
        #pragma omp for 
        for (int i=1; i<N-1; i++){
            delta = fabs(u_new[i]-u[i]);
            if(delta > maxdelta) maxdelta = delta;
        }
        deltas[number] = maxdelta;

        #pragma omp barrier
        //одна из нитей смотрит, выполнено ли условие окончания цикла
        #pragma omp single
        {
            globalmax = 0;
            for (int i = 0; i < cores; i++){
                if(deltas[i] > globalmax){
                    globalmax = deltas[i];
                }
            }
            if (globalmax < eps){
                flag = 1;
            }
            count++;
        }
        if(flag==1){break;}

        //если не break, то переприсваиваем массивы
        #pragma omp for 
        for (int i=1; i<N-1; i++){
            u[i] = u_new[i];
        }
    }
    }

    printf("%d steps\n",count);
    if ((ff = fopen("seqres_par", "w+")) == NULL){
       printf("Can't open file\n"); free(u); free(u_new); free(deltas);
        exit(-1);
    }
    
    for(i=0; i<N; i++)
        fprintf(ff, "%f\n", u_new[i]);
        
        fclose(ff); free(u); free(deltas); free(u_new);
}