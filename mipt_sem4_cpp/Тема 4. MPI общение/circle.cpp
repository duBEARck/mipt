#include <mpi.h>

int main(int argc, char*argv[]){
    int st;
    MPI_Status status;
    st = MPI_Init(&argc,&argv);
    if (st != MPI_SUCCESS){
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    int size;
    int rank;
    st = MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
    st = MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}

    int a;
    if (rank == 0){
        a = 0;
    }else{
        st = MPI_Recv(&a, 1, MPI_INT, rank-1, 1, MPI_COMM_WORLD, &status);
        if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
        printf("RANK: %d, RECIEVED: %d FROM %d\n", rank, a, status.MPI_SOURCE);
    }
    a += rank;
    int sent_to;
    if (rank == size-1){
        sent_to = 0;
    }else{
        sent_to = rank+1;
    }
    st =  MPI_Send(&a, 1, MPI_INT, sent_to, 1, MPI_COMM_WORLD);
    if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}

    printf("RANK: %d, SENT: %d TO: %d\n", rank, a, sent_to);

    if (rank == 0){
        st = MPI_Recv(&a, 1, MPI_INT, size-1, 1, MPI_COMM_WORLD, &status);
        if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
        printf("RANK: %d, RECIEVED: %d FROM %d\n", rank, a, status.MPI_SOURCE);
    }

    

    MPI_Finalize();
    return 0;
}