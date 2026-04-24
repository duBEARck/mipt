#include <mpi.h>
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

    int N;
    if (rank == 0){
        std::ifstream file("N.dat");
        file >> N;
        for (int i = 1; i<size; i++){
            st =  MPI_Send(&N, 1, MPI_INT, i, 1, MPI_COMM_WORLD);
            if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
        }
    }else{
        st = MPI_Recv(&N, 1, MPI_INT, 0, 1, MPI_COMM_WORLD, &status);
        if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
    }

    double S = 0;
    double h = 2.0/N;
    int base = N/size;
    int start; int final;
    start = rank*base;
    if (rank != size - 1){
        final = base;
    }else{
        final = base + N % size;
    }
    double f_0 = sqrt(4 - (h*start)*(h*start));
    double f_1 = sqrt(4 - (h*(start+1)*h*(start+1)));
    int i = 1;

    while(i <= final){
        S += h * 0.5 * (f_0 + f_1);
        f_0 = f_1;
        if (i == final){
            break;
        }
        i++;
        f_1 = sqrt(4 - (h*(start+i))*(h*(start+i)));
    }
    double S_i;
    if (rank == 0){
        for (int i = 0; i< size-1; i++){
            st = MPI_Recv(&S_i, 1, MPI_DOUBLE, MPI_ANY_SOURCE, 1, MPI_COMM_WORLD, &status);
            if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
            S += S_i;
        }
        std::cout<<S<<std::endl;
    }else{
        st =  MPI_Send(&S, 1, MPI_DOUBLE, 0, 1, MPI_COMM_WORLD);
        if (st != MPI_SUCCESS){MPI_Abort(MPI_COMM_WORLD, 1);}
    }

    MPI_Finalize();
    return 0;
}