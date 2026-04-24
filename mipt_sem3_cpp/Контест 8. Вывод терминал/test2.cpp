#include <cstdio>
#include <iostream>
#include <cassert>
#include <iterator>
#include <vector>

void example1(){
    std::istream_iterator<int> it(std::cin);
    std::vector<int> v(5);
    for (int i = 0; i< 5; ++i, ++it){
        v[i] = *it;
    }
    for (int& el : v){
        std::cout << el << ' ';
    }
    std::cout<<std::endl;
}

template<typename T>
class istream_iterator {
    std::istream* in = nullptr; //Откуда читаем
    T value;                    //Что читаем
public:
    using interator_category = std::input_iterator_tag;
    using pointer = T*;
    using value_type = T;
    using reference = T&;
    using difference_yype = int;

    istream_iterator(std::istream& is): in(&is){
        *in >> value;
    }
    istream_iterator() {};
    istream_iterator& operator++(){
        if(!(*in >> value)){
            *this = istream_iterator();
        }
        return *this;
    }
    T& operator*(){
        return value;
    }

    bool operator !=(const istream_iterator<T>& other){
        return in == other.in;
    }
};


int main(){
    std::istream_iterator<int> it(std::cin);
    std::vector<int> v(5);
    std::copy(it, istream_iterator<int>(), v.begin()); //или можно ctrl+D для завершения ввода
    for (int& el : v){
        std::cout << el << ' ';
    }
    std::cout<<std::endl;
}