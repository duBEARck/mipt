#include <mpi.h>

int main(int argc, char*argv[]){
    int st;
    st = MPI_Init(&argc,&argv);
    if (st != MPI_SUCCESS){
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    printf("Hello\n");
    MPI_Finalize();
    return 0;
}