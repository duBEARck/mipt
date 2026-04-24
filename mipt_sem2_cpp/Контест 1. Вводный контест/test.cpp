#include <iostream>
#include <string>

int main(){
    using std::cout, std::cin, std::endl, std::string;
    string str; // непосредственно строка
    
    cin >> str;
    for (auto ch : str){  //for element in str
        ch += 1;
        cout << ch << endl;
    }
    cout << str << endl;

    char c; // один символ строки
    cin >> c;
    cout << c << endl;





    //для лабы:
    int N = 50;
    //-DN == 100;
    //то же самое, что
    #define N 100

    int n;
    float*p = new float[n]; //выделяет память; р указывает, где эта новая память начинается
    //но не чистит. Чтобы почистить:
    delete []p; //[] показывает, что это массив, а не только int p

    int*p2 = new int;
    delete p2; //аналогично, но если просто число

    
}