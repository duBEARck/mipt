#include <iostream>
#include <math.h>
#include <string>

int main(){
    int a,b;
    std::cin >> a >>b;
    double c;
    c = a*a + b*b;
    c = sqrt(c);
    std::cout << c << std::endl;
}

//void sort(void*start, void*end, size_t size, bool (comp*)(void*lhs, void*rhs) ){ //end обычно указывает не на последний, а на пустое место за последним
//    if (comp(lhs, rhs)){
        //...
//    }
//}
bool my_comp(void*lhs, void*rhs){
    int*i_lhs = reinterpret_cast<int*>(lhs); //void нельзя разыменовать 
    int*i_rhs = reinterpret_cast<int*>(rhs);
    return *i_lhs < *i_rhs;
}

struct Book{
    int pages;
    std::string author;
    std::string name;
    int year;
};

bool my_comp(void*lhs, void*rhs){
    Book*b_lhs = reinterpret_cast<Book*>(lhs);
    Book*b_rhs = reinterpret_cast<Book*>(rhs);
    return b_lhs->year < b_rhs->year;
}

