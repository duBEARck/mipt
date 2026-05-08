#include <stdio.h>   
#include <stdlib.h>  
#include <omp.h>
#include <math.h>    
#include <mpi.h>    

int main(int argc, char *argv[]){
    
    int st;
    int req = MPI_THREAD_SERIALIZED;
    int prov;
    MPI_Status status;
    st = MPI_Init_thread(&argc,&argv,req, &prov);
    if (st != MPI_SUCCESS){
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    if (req != prov){
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    int size;
    int rank;
    st = MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
    st = MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}

    int N = 0;
    FILE *ff;
    //Читаем N на rank 0
    if (rank == 0) {
        if (argc > 1) {
            N = atoi(argv[1]);
        }
        if (N <= 0) {
            printf("Set N to 1000\n");
            N = 1000;
        } else {
            printf("Set N to %d\n", N);
        }
    }
    //Рассылаем N всем рангам
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    
    int cores = omp_get_num_procs();
    int i;

    double eps=1.e-6;
    double h, tau;
    double *u_j, *unew_j, *deltas, *send_buf;
    h = 1.0/N;
    tau = 0.5*(h*h);
    N = N+1;


    //Зоны ответственности MPI
    int zone;
    int length;
    if (rank != size-1){
        zone = N/size;
    }else{
        zone = N/size + N%size;
    }
    //учитываем наслаивающиеся края:
    if (rank == 0 or rank == size-1){
        length = zone + 1;
    }else{
        length = zone + 2;
    }

    //массивы
    if((u_j = (double*)malloc((length)*sizeof(double))) == NULL){
	    printf("Can't allocate memory for u_j\n");
	    MPI_Abort(MPI_COMM_WORLD, 1);
    }
    if((unew_j = (double*)malloc((length)*sizeof(double))) == NULL){
	    printf("Can't allocate memory for unew_j\n");
	    free(u_j);
	    MPI_Abort(MPI_COMM_WORLD, 1);
    }
    //массив с максимумами от каждой нити
    if((deltas = (double*)malloc((cores)*sizeof(double))) == NULL){
	    printf("Can't allocate memory for deltas\n");
	    free(deltas);
	    MPI_Abort(MPI_COMM_WORLD, 1);
    }

    //переменная, для сравнения с эпсилоном
    double localmax = 0;
    double globalmax = 0;

    int count = 0;
    int flag = 0;

    //начальные условия
    for(i=0; i<length; i++){
	    u_j[i] = 0;
        unew_j[i] = 0;
    }
    if (rank == 0){
        unew_j[0] = u_j[0] = 1.0;
    }
    if (rank == size-1){
        unew_j[length-1] = u_j[length-1] = 0;
    }

    #pragma omp parallel shared(u_j, unew_j, deltas, count, flag) num_threads(cores)
    {
    int number =  omp_get_thread_num();
    double maxdelta = 0;
    while(1){
        
        #pragma omp for 
        for (int i=1; i<length-1; i++){
            unew_j[i] = u_j[i]+(tau/(h*h))*(u_j[i-1]-2*u_j[i]+u_j[i+1]);
        }

        //нахождение максимума для каждой нити и присваивание в массив deltas
        maxdelta = 0;
        deltas[number] = 0;
        double delta = 0;
        #pragma omp for 
        for (int i=1; i<length-1; i++){
            delta = fabs(unew_j[i]-u_j[i]);
            if(delta > maxdelta) maxdelta = delta;
        }
        deltas[number] = maxdelta;

        #pragma omp barrier
        //нулевой ранг будет проверять, выполнено ли условие выхода из цикла
        #pragma omp single
        {
            localmax = 0;
            for (int i = 0; i < cores; i++){
                if(deltas[i] > localmax){
                    localmax = deltas[i];
                }
            }
            st = MPI_Reduce(&localmax, &globalmax, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
            if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
            flag = 0;
            if (rank == 0){ if (globalmax < eps){flag = 1;} }
            st = MPI_Bcast(&flag, 1, MPI_INT, 0, MPI_COMM_WORLD);
            if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
        }

        if (flag){
            break;
        }

        #pragma omp single
        {
            count++;
        }
        
        //если не break, то переприсваиваем массивы
        #pragma omp for 
        for (int i=1; i<length-1; i++){
            u_j[i] = unew_j[i];
        }


        //Обмен границами MPI
        #pragma omp single
        {
            if (rank != size-1){
                //все кроме последнего отправляют следующему правую границу
                st = MPI_Send(&u_j[length-2], 1, MPI_DOUBLE, rank+1, 1, MPI_COMM_WORLD);
                if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
            }
            if (rank != 0){
                //все кроме нулевого получают от предыдущего левую границу
                st = MPI_Recv(&u_j[0], 1, MPI_DOUBLE, rank-1, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
            }
            if (rank != 0){
                //все кроме нулевого отправляют предыдущему левую границу
                st = MPI_Send(&u_j[1], 1, MPI_DOUBLE, rank-1, 1, MPI_COMM_WORLD);
                if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
            }

            if (rank != size-1){
                //все кроме последнего получают от следующего правую границу
                st = MPI_Recv(&u_j[length-1], 1, MPI_DOUBLE, rank+1, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
            }
        }

    }
    }


    //делаем массив без границ (только с теми данными, что вычислял исполнитель):
    if((send_buf = (double*)malloc((zone)*sizeof(double))) == NULL){
	    printf("Can't allocate memory for send_buf\n");
	    MPI_Abort(MPI_COMM_WORLD, 1);
        }
    if (rank == 0){
        for (int i = 0; i < zone; i++){
        send_buf[i] = unew_j[i];
        }
    }else{
        for (int i = 0; i < zone; i++){
            send_buf[i] = unew_j[i+1];
        }
    }
    //на нулевом ранге -- массив для итогов
    double *u = NULL;
    int *recvcounts = NULL;
    int *displs = NULL;

    if (rank == 0) {
        if((u = (double*)malloc((N)*sizeof(double))) == NULL){
	    printf("Can't allocate memory for u\n");
	    MPI_Abort(MPI_COMM_WORLD, 1);
        }
        if((recvcounts = (int*)malloc((size)*sizeof(int))) == NULL){
	    printf("Can't allocate memory for recvcounts\n");
	    MPI_Abort(MPI_COMM_WORLD, 1);
        }
        if((displs = (int*)malloc((size)*sizeof(int))) == NULL){
	    printf("Can't allocate memory for displs\n");
	    MPI_Abort(MPI_COMM_WORLD, 1);
        }

        for (int i = 0; i < size; i++) {
            if (i != size - 1)
                recvcounts[i] = N / size;
            else
                recvcounts[i] = N / size + N % size;
        }

        displs[0] = 0;
        for (int i = 1; i < size; i++) {
            displs[i] = displs[i-1] + recvcounts[i-1];
        }
    }


    st = MPI_Gatherv(send_buf, zone, MPI_DOUBLE, u, recvcounts, displs, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}

    if (rank == 0){
        printf("%d steps\n",count);
        if ((ff = fopen("seqres_par", "w+")) == NULL){
           printf("Can't open file\n"); free(u); free(u_j); free(unew_j); free(send_buf);
           MPI_Abort(MPI_COMM_WORLD, 1);
        }
    
        for(i=0; i<N; i++)
           fprintf(ff, "%f\n", u[i]);
        
        fclose(ff); free(u); 
    }

    free(u_j); free(unew_j); free(send_buf); free(deltas);

    MPI_Finalize();
    return 0;
}      