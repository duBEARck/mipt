#include <mpi.h>
#include <fstream>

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

    int sendbuf[rank+1];
    for (int i = 0; i < rank+1; i++){
        sendbuf[i] = rank+1;
    }

    int recvcounts[size];
    int displs[size];
    for (int i = 0; i < size; i++){
        recvcounts[i] = i+1;
        if (i == 0){
            displs[0] = 0;
        }else{
            displs[i] = displs[i-1] + recvcounts[i-1] + i;
        }
    }

    int N = size * size;    
    int *arr = 0;           

    if (rank == 0){
        arr = new int[N]();       
    }

    st = MPI_Gatherv(sendbuf, rank+1, MPI_INT, arr, recvcounts, displs, MPI_INT, 0, MPI_COMM_WORLD);
    if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}

    if (rank == 0){
        std::ofstream file("numbers.txt");
        for (int i = 0; i < N; i++) {
            file << arr[i] << " ";
        }
        file << std::endl;
        file.close();

        delete[] arr;
    }

    MPI_Finalize();
    return 0;
}