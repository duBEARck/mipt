#include <iostream>
#include <fstream>
#include <string>

void part_1(){
    std::ifstream file("input.txt",std::ios_base::in);
    std::string string;
    while (std::getline(file, string)) {
        std::cout<<string<<std::endl;
    }
}

void part_2(){
    std::ifstream input("input.txt",std::ios_base::in);
    std::ofstream output("output.txt");
    std::string string;
    while (std::getline(input, string)) {
        output << string << std::endl;
    }
}


#include <sstream>
#include <iomanip>

void part_3(){
    std::ifstream input("input.txt",std::ios_base::in);
    int N, M;
    input >> N >> M;
    input.ignore();

    for (int i = 0; i<N; ++i){
        std::string string;
        std::getline(input, string);
        std::stringstream ss(string);
        std::string cell;

        for (int j=0; j<M; ++j){
            std::getline(ss, cell, ',');
            std::cout<<std::setw(10) << cell;
            if (j < M-1){
                std::cout << " ";
            }else{
                std::cout << std::endl;
            }
        }
    }

}

int main(){
    part_3();
}