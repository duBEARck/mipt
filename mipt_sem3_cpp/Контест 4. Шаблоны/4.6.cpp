//Напишите функцию с двумя шаблонными параметрами, которая переводит тип U в тип T, сохраняя порядок битов.

#include <iostream>

template<typename T>
T min(const T& a, const T& b){
    return (a < b? a : b);
}

#include <cstring>

template<typename T, typename U>
T bitCast(U value) {
    T result{};
    std::memcpy(&result, &value, std::min(sizeof(T), sizeof(U)));
    return result;
}

int main(){
    int a = 5;
    std::cout<< bitCast<double, int>(a) << std::endl;

}