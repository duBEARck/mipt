#include <iostream>
#include <chrono>
#include <random>

int main(){
    unsigned seed = 1001;
    std::default_random_engine rng(seed);


        std::uniform_int_distribution<unsigned> dstr(0,10);

        for(unsigned cnt = 10; cnt != 0 ; --cnt){
            std::cout<<dstr(rng)<<std::endl;
        }

}