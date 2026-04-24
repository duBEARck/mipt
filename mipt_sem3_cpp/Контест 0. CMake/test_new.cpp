//допустим мы запускаем g++ main.cpp. Что происходит?
// 1. Все  # по типу #include<iostream>
//    на деле сюда подставляется отдельный файл 
// 2. Компиляция + ассемблирование
// 3. Линковка

//А если несколько файлов: main.cpp, lib1.cpp и lib2.cpp
//    включаем заголовочный файл: можно вот так (лучше не надо) #include "lib1.cpp"
//    обычно делают разделение на заголовочный файл (.hpp или .h) и реализовочный (.cpp)
//    и делаем #include "lib1.h"


//    g++ -E main.cpp -o pre_main.cpp, где -E делает препроцессорный процесс (т.е. просто постановку)
// можно  g++ -E main.cpp -o pre_main.cpp -DN=100, где -DN=100 мы Defin'им N через компилятор
// g++ --help    для просмотра команд 

// g++ test_new.cpp test_lib.cpp

#include "test_lib.h"

#define MAX(a,b) ((a) < (b) ? (a) : (b)) //приколы с макросом: по сути -- текстовая замена

#ifndef N
#define N 10
#endif

int main(){
    MAX(1,2);
    return foo(N);
}

//make и мануал man make
//делаем фай Makefile
//в ней пишем:
// g++ main.cpp lib.cpp <- кого компилировать

// пишем make 
// (каждый раз надо удалять старую компиляцию при помощи rm 'имя' и снова писать make или make clear (см. Makefile) )

//также есть cmake с CMakeLists.txt