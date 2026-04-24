#include <iostream>
#include <chrono>
#include <random>


void znacheniya(int (&arr)[1000000]){
    for (int i = 1; i<1000001; i++){
        arr[i-1] = i;
    }
}
int find_perebor(int A[1000000], int N, int x){
    for (int i=0; i<N; i++){
        if (A[i] == x){
            return i;
        }
    }
    return -1;
}

bool find_binpoisk(int A[1000000], int N, int x){
    int a = 0;
    int b = N;
    int result;
    while (a <= b){
        int mid = (a+b)/2;
    
        if (A[mid] == x){
            return true;
        } else if (A[mid] < x ){
            a = mid+1;
            result = mid;
        } else {
            b = mid-1;
        }

    }
    if (A[result] == x){
        return true;
    }else{
        return false;
    }
}


void task1(){
    unsigned seed = 1001;
    std::default_random_engine rng(seed);

    int A[1000000];
    znacheniya(A);
    int x = 1000001;
    for(int N=100; N<1000001; N+=10000){
        std::uniform_int_distribution<unsigned> dstr(0,N-1);
        auto begin = std::chrono::steady_clock::now( );
        for(unsigned cnt = 100000; cnt != 0 ; --cnt){
            x = A[dstr(rng)]; //берём любой элемент массива, то есть находим среднее значение для данного N;
            //при нахождении наибольшего времени, оставляем x = 1000001 (число, не представленное в массиве);
            find_perebor(A, N, x);
        }
        auto end = std::chrono::steady_clock::now();
        auto time_span =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - begin);

        std::cout << time_span.count() << std::endl;

    }

    std::cout<<"\n\n" ;


    for(int N=100; N<1000001; N+=5000){
        std::uniform_int_distribution<unsigned> dstr(0,N-1);
        auto begin = std::chrono::steady_clock::now( );
        for(unsigned cnt = 100000; cnt != 0 ; --cnt){
            x = A[dstr(rng)]; //аналогично: берём любой элемент массива, то есть находим среднее значение для данного N;
            //аналогично: при нахождении наибольшего времени, оставляем x = 1000001 (число, не представленное в массиве);
            find_binpoisk(A, N, x);
        }
        auto end = std::chrono::steady_clock::now();
        auto time_span =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - begin);

        std::cout <<time_span.count() << std::endl;

    }
}








bool find_pair_perebor(int A[1000000], int N, int x){
    for (int i = 0; i < N-1; i++){
        for (int j =i+1; j<N; j++){
            if (A[i] + A[j] == x){
                return true;
            }
        }
    }
    return false;
}

bool find_pair_lineral(int A[1000000], int N, int x){
    int a = 0;
    int b = N - 1;
    while (a < b) {
        int sum = A[a] + A[b];

        if (sum == x) {
            return true;
        } else if (sum < x) {
            a += 1 ;
        } else {
            b -= 1;
        }
    }
    return false;
}


void task2(){
    unsigned seed = 1001;

    int A[1000000];
    znacheniya(A);
    int x = 2000001;
    for(int N=100; N<1000001; N+=10000){
        auto begin = std::chrono::steady_clock::now( );
        for(unsigned cnt = 1; cnt != 0 ; --cnt){
            find_pair_perebor(A, N, x);
        }
        auto end = std::chrono::steady_clock::now();
        auto time_span =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - begin);

        std::cout << time_span.count() << std::endl;

    }

    std::cout<<"\n\n" ;

    for(int N=100; N<1000001; N+=10000){
        auto begin = std::chrono::steady_clock::now( );
        for(unsigned cnt = 10000; cnt != 0 ; --cnt){
            find_pair_lineral(A, N, x);
        }
        auto end = std::chrono::steady_clock::now();
        auto time_span =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - begin);

        std::cout <<time_span.count() << std::endl;

    }
}








void strategy_1(int (&A)[1000000], int N, int x){
    int i =find_perebor(A, N, x);
    if (i != -1){
        int c = A[0];
        A[0] = A[i];
        A[i] = c;
    }
}

void strategy_2(int (&A)[1000000], int N, int x){
    int i =find_perebor(A, N, x);
    if (i != -1 and i != 0){
        int c = A[i-1];
        A[i-1] = A[i]; 
        A[i] = c;
    }
}

void strategy_3(int (&A)[1000000], int N, int x, int (&B)[1000000]){
    int i =find_perebor(A, N, x);
    if (i != -1){
        B[i] += 1;
        if (i != 0){
            if (B[i] > B[i-1]){
                int c = A[i-1];
                A[i-1] = A[i]; 
                A[i] = c;

                c = B[i-1];
                B[i-1] = B[i]; 
                B[i] = c; 
            }
        }
    }
}

void task3(){
    unsigned seed = 1001;
    std::default_random_engine rng(seed);

    
    for(int N=100; N<1000001; N+=10000){
        int A[1000000];
        znacheniya(A);
        int x;
        std::uniform_int_distribution<unsigned> dstr(N/2, N);
        // при равномерном распределении значений я брал dstr(0,2*N),  при неравномерном -- dstr(N/2, N);
        auto begin = std::chrono::steady_clock::now( );
        for(unsigned cnt = 100000; cnt != 0 ; --cnt){
            x = dstr(rng);
            strategy_1(A, N, x);
        }
        auto end = std::chrono::steady_clock::now();
        auto time_span =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - begin);

        std::cout << time_span.count() << std::endl;
    }

    std::cout<<"\n\n" ;

    for(int N=100; N<1000001; N+=10000){
        int A[1000000];
        znacheniya(A);
        int B[1000000]={0};
        int x;
        std::uniform_int_distribution<unsigned> dstr(N/2, N);
        // при равномерном распределении значений я брал dstr(0,2*N),  при неравномерном -- dstr(N/2, N);
        auto begin = std::chrono::steady_clock::now( );
        for(unsigned cnt = 100000; cnt != 0 ; --cnt){
            x = dstr(rng);
            strategy_2(A, N, x);
        }
        auto end = std::chrono::steady_clock::now();
        auto time_span =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - begin);

        std::cout << time_span.count() << std::endl;
    }

    std::cout<<"\n\n" ;

    for(int N=100; N<1000001; N+=10000){
        int A[1000000];
        znacheniya(A);
        int B[1000000]={0};
        int x;
        std::uniform_int_distribution<unsigned> dstr(N/2, N);
        // при равномерном распределении значений я брал dstr(0,2*N),  при неравномерном -- dstr(N/2, N);
        auto begin = std::chrono::steady_clock::now( );
        for(unsigned cnt = 100000; cnt != 0 ; --cnt){
            x = dstr(rng);
            strategy_3(A, N, x, B);
        }
        auto end = std::chrono::steady_clock::now();
        auto time_span =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - begin);

        std::cout << time_span.count() << std::endl;
    }
}

int main(){   
    task3();
}