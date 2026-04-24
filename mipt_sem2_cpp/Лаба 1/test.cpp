#include <iostream>
#include <ostream>
#include <string>
#include <bitset>

int main(){
    int *ptr = new int[10]; 
    float *ptr2 = new float;
    std::bitset<64> b((unsigned long long)ptr);
    std::cout<<std::hex << ptr << " " << ptr2 << std::endl;
//valgrind
//valgrind ./main <- отслеживание утёкшей памяти
    delete []ptr;
    delete ptr2;

    int *ptr3 = nullptr; //пустой, неопределённое поведение
    // int *ptr4; не выделяет память - не делать так
}