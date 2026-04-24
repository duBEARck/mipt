#include <iostream>

int main(){
    unsigned N;
    std::cin>>N;
    unsigned* arr = new unsigned[N];
    for(unsigned i=0; i<N; ++i){
        std::cin>>arr[i];
    }
    unsigned L;
    std::cin>>L;
    unsigned max = 1;
    unsigned j = 0;
    for (unsigned i=0; i<N; ++i){
        while (arr[i] - arr[j] > L){
            ++j;
        }
        max = std::max(max, i-j+1);
    }
    std::cout<<max<<std::endl;
    delete[] arr;
}