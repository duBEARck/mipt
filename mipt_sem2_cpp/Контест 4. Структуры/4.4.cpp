#include <iostream>

struct VectorN{
    unsigned N;
    double* cords = new double[N];
};

VectorN sum(unsigned N, VectorN v1, VectorN v2){
    VectorN v = {N};
    for (int i=0; i<N; ++i){
        v.cords[i] = v1.cords[i] + v2.cords[i];
    }
    return v;
}

int main(){
    unsigned N;
    std::cin >> N;
    VectorN v1 = {N};
    VectorN v2 = {N};
    for (int i=0; i<N; i++){
        std::cin>>v1.cords[i];
    }
    for (int i=0; i<N; i++){
        std::cin>>v2.cords[i];
    }
    VectorN v = sum(N, v1,v2);
    std::cout<<N<<" ";
    for (int i=0; i<N-1; i++){
        std::cout<<v.cords[i]<<" ";
    }
    std::cout<<v.cords[N-1]<<std::endl;
    delete[] v1.cords;
    delete[] v2.cords;
}