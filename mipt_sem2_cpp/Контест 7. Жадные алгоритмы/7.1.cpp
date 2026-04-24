#include <iostream>

//1, 7, 28, 49, 63, 98

int main(){
    unsigned number;
    unsigned count = 0;
    std::cin>>number;
    while (number != 0){
        if (number / 98 >= 1){
            ++count;
            number -= 98;
        }else if (number / 63 >= 1){
            ++count;
            number -= 63;
            }else if (number / 49 >= 1){
                ++count;
                number -= 49;
                }else if (number / 28 >= 1){
                    ++count;
                    number -= 28;
                    }else if (number / 7 >= 1){
                        ++count;
                        number -= 7;
                        }else if (number / 1 >= 1){
                            ++count;
                            number -= 1;
                        }
    }
    std::cout<<count<<std::endl;
    return 0;
}