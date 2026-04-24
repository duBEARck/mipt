#include <iostream>

int main(){
    long unsigned m;
    long unsigned n;
    unsigned natural=1;
    std::cin>>m>>n;
    while (m != 0){
        if (m*natural >= n){
            m = m*natural-n;
            n = n*natural;
            if (m!= 0){
                std::cout<<natural<<" ";
            }
        }
        ++natural;
    }
    std::cout<<natural-1<<std::endl;
}