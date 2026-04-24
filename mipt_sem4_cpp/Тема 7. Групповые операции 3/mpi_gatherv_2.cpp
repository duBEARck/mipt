#include <mpi.h>
#include <stdlib.h>
#include <fstream>
#include <cmath>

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

    srandom(rank+1);
    int lenght = random() % 7 + 1;
    double item = sqrt(rank);
    double *sendbuf = new double[lenght];
    for (int i = 0; i < lenght; ++i) {
        sendbuf[i] = item;
    }

    int arr[size];
    st = MPI_Gather (&lenght, 1, MPI_INT, &arr, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}

    int N = 0;
    int recvcounts[size];
    int displs[size];
    for (int i = 0; i<size; i++){
        N += arr[i];
        recvcounts[i] = arr[i];
        if (i==0){
            displs[i] = 0;
        }else{
            displs[i] = displs[i-1] + recvcounts[i-1];
        }
    }
    double *final = 0;
    final = new double[N]();


    st = MPI_Gatherv(sendbuf, lenght, MPI_DOUBLE, final, recvcounts, displs, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}

    if (rank == 0){
        std::ofstream file("numbers.txt");
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < recvcounts[i]; j++) {
                file << final[displs[i] + j] << " ";
            }
            file << std::endl;
        }
        file.close();

    }
    delete[] final;
    delete[] sendbuf;

    MPI_Finalize();
    return 0;
}