// Напишите шаблонные реализации min - находит минимум из двух однотипных объектов, 
// max - находит минимум из двух однотипных объектов, greater - возвращает true, 
// если первый аргумент больше второго, less - обратное к greater.

#include <iostream>

template<typename T>
T max(const T& a, const T& b){
    return (a < b? b : a);
}

template<typename T>
T min(const T& a, const T& b){
    return (a < b? a : b);
}

template<typename T>
bool greater(const T& a, const T& b){
    return (a>b);
}

template<typename T>
bool less(const T& a, const T& b){
    return (a<b);
}

int main(){
    std::cout<< max(1,2) << " " << min(1.45, 2.99) << " " << greater(2, 1) << " " << less(2, 1) << std::endl;
}