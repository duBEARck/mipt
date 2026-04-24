#include <iostream>

//void*parametr

//copy_nbytes(void*dst< void*const src, size_t bytes)

//copy_fromdouble(void*dst, double*const src){
// *dst = *src - неправильно: непонятно сколько байт
// dst = src - неправильно: чё ваще?
// copy_nbytes(dst,reinterpret_cast<к какому типу хотим привести, в данном случае void*const>(scr), sizeof(double));
    // double*const -> void*const
//}

struct Node{
    int data;
    Node*next;
}; 

//ссылка полностью копирует свойства элемента &
//указатель хранит лишь указатель, поэтому сверху определено корректно *

struct list{
    std::size_t size;
    Node*head;
};

