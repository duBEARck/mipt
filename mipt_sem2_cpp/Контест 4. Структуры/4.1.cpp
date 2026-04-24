#include <iostream>
#include <string>

struct Student{
    std::string name;
    double score;
};

int main(){
    unsigned n;
    std::cin >> n;
    Student* students = new Student[n];

    double average=0;
    for (int i=0; i<n; ++i){
        std::cin>> students[i].name;
        std::cin>>students[i].score;
        average += students[i].score;
    }
    std::cout<< (average/n)<<std::endl;
    delete[] students;
}