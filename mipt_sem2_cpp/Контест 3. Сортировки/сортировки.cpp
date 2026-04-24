#include <iostream>

#define N 3
#define M 2
#define L N+M

void readArray(int (&arr)[N]){
    for (int i=0; i < N; ++i){
        int a;
        std::cin >> a;
        arr[i] = a;
    }
}
void readArray(int (&arr)[M]){
    for (int i=0; i < M; ++i){
        int a;
        std::cin >> a;
        arr[i] = a;
    }
}
void printArray(int (&arr)[N]){
    for (int i=0; i<N-1; ++i){
        std::cout<<arr[i]<<" ";
    }
    std::cout<<arr[N-1] <<std::endl;
}


void bubble(int (&arr)[N]){
    for (unsigned _=0; _ < N-1; ++_){
        for (unsigned i=0; i<N-1; ++i){
            if (arr[i] > arr[i+1]){
                std::swap(arr[i], arr[i+1]);
            }
        }
    }
}

void selection(int (&arr)[N]){
    for (unsigned i = 0; i< N; ++i){
        unsigned idmax = 0;
        for (unsigned j=1; j<N-i; ++j){
            if (arr[j] > arr[idmax]){
                idmax = j;
            }
        }
        std::swap(arr[idmax], arr[N-1-i]);
    }
}

void insert(int (&arr)[N]){
    for (unsigned i =1; i<N; ++i){
        for (unsigned j=0; j<=i; ++j){
            if (arr[i] < arr[j]){
                std::swap(arr[i], arr[j]);
            }
        }
    }
}

void insert_2(int (&arr)[N]) {
    for (unsigned i =1; i < N; ++i) {
        int key = arr[i];
        unsigned j = i;
        while (j > 0 and arr[j-1] > key) {
            arr[j] = arr[j-1];
            --j;
        }
        arr[j] = key;
    }
}

void merge(int (&a)[N], int (&b)[M], int (&c)[L]){
    unsigned i=0; unsigned j=0;
    unsigned k = 0;
    while ( i< N and j< M){
        if (a[i] > b[j]){
            c[k] = b[j];
            ++j;
        }else{
            c[k] = a[i];
            ++i;
        }
        ++k;
    }
    if (i < N){
        while (i<N){
            c[k] = a[i];
            ++i;
            ++k;
        }
    }else{
        while (j<M){
            c[k] = b[j];
            ++j;
            ++k;
        }
    }
}


int main(){
    int a[N]; readArray(a);
    insert(a);
    printArray(a); 
}