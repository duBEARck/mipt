//Реализуйте шаблонную функцию чтения массива, где размер массива передается через шаблонный параметр.
//Внутри функции чтения память не выделяется, уже все сделано вне функции.

#include <cstddef>
#include <iostream>

template <typename T, size_t const arr_size>
void read_array(T* arr){
    for (size_t i = 0; i < arr_size; ++i){
        std::cin >> arr[i];
    }
}

//Реализуйте шаблонную функцию вывода массива, где размер массива передается через шаблонный параметр.

template<typename T, size_t arr_size>
void print_array(T* arr){
  size_t i = 0;
    while (i < arr_size-1){
        std::cout << arr[i] << " "; 
        ++i;
    }
    std::cout << arr[i] << std::endl;
}

//Напишите шаблонную функцию суммирования элементов массива. 
//В качестве шаблонных параметров передаются тип элементов массива и размер массива. 

template<typename T, size_t arr_size>
T sum_array(T* arr){
    T sum = 0;
    for (size_t i = 0; i < arr_size; ++i){
        sum += arr[i];
    }
    return sum;
}

int main() {
  unsigned arr[5] = {1, 2, 3, 4, 5};
  std::cout << sum_array<unsigned, 5>(arr) << std::endl;
  return 0;
}