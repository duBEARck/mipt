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

    int N = 120;
    int zone;
    if (N%size == 0){
        zone = N / size;
    }else{
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    int arr[zone];
    for (int i = 0; i < zone; i++){
        arr[i] = rank;
    }
    int full[N];


    st = MPI_Gather (&arr, zone, MPI_INT, &full, zone, MPI_INT, 0, MPI_COMM_WORLD);
    if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}


    if (rank == 0){
        std::ofstream file("numbers.txt");
        
        for (int i = 0; i < N; i++) {
            file << full[i] << " ";
        }
        file << std::endl;

        file.close(); 
    }

    MPI_Finalize();
    return 0;
}