#include <iostream>

#define N 10

void readArray(int (&arr)[N]){
    for (int i=0; i < N; i++){
        int a;
        std::cin >> a;
        arr[i] = a;
    }
}

void printArray(int (&arr)[N]){
    for (int i=0; i<N-1; i++){
        std::cout<<arr[i]<<" ";
    }
    std::cout<<arr[N-1] <<std::endl;
}

void reverseArray(int (&arr)[N]){
    int A;
    for (int i =0; i < N/2; i++){
        A = arr[i];
        arr[i] = arr[N-1-i];
        arr[N-1-i] = A;
    }
}

void shiftArrayRight(int (&arr)[N]){
    int A = arr[N-1];
    for (int i = 0; i < N-1; i++){
        arr[N-1-i] = arr[N-2-i];
    }
    arr[0] = A;
}

void shiftPartArrayLeft(int (&arr)[N], int n){
    int A = arr[n];
    for(int i = n; i < N; i++){
        arr[i] = arr[i+1];
    }
    arr[N-1] = A;
}

int negatives(int arr[N]){
    int K = 0;
    for (int i = 0; i < N; i++){
        if (arr[i] <0){
            K+= 1;
        }
    }
    return K;
}

void moveNegativeToEnd(int (&arr)[N]){
    int k = 0;
    int K = negatives(arr);
    int j = 0;
    if (K != N and K != 0){
        while (j < N){
            if (arr[j]<0){
                shiftPartArrayLeft(arr, j);
                k += 1;
            }else{
                j += 1;
            }
            if (k == K){
                j = N;
            }
        }
    }
}

int pow(int x, int a){
    int A=1;
    for(int _ = 0; _<a; _++){
        A = A * x;
    }
    return A;
}

int findLastZero(int (&arr)[N]){
    int A = 0;
    int i = 0;
    int d = (int)( N / pow(2,i) );
    while (d != 1){
        d = (int)( N / pow(2,i) ) + 1;
        if (arr[A + d] == 0){
            A = A + d;
        }
        i += 1;
    }
    return A;
}

int find_unique(int (&arr)[N]){
    int k = 0;
    for (int i = 0; i<N-1; i++){
        for (int j = i+1; j<N; j++){
            if(arr[i] == arr[j]){
                k += 1;
                arr[j] = arr[N-1];
            }
        }
        if (k==0){
            return arr[i];
        }
        k = 0;
    }
    return arr[N-1];

}

int main(){
    int arr[N];
    readArray(arr);
    std::cout<<find_unique(arr)<<std::endl;
    return 0;
}