#include <iostream>
#include <fstream>
#include <cassert>
#include <string>

int main(){
    std::ofstream file("my_file.txt",std::ios_base::app); //ofstream это запись, ifsrtream - чтение
                                    //режим открытия файла  
    file << "Some text";
    //assert(false); //тогда останется пустым

    std::ifstream file_2("my_file.txt",std::ios_base::in);
    std::string str;
    file_2 >> str;
    std::cout << str <<std::endl;
    assert(file_2.is_open()); //проверка, что файл вообще открылся (если запретить читать файл, то он не откроется без ошибки)
}