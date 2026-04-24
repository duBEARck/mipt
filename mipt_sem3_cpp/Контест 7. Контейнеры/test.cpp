#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include<utility>
#include<memory>

struct S{
    int get_x() const{ //функция не должна менять переменную
                       //однако внутри функции можно менять внутренность при помощи:
        ++cnt;         //mutable
        return x;
    };
    int x{0};
    mutable int cnt{0}; // mutable - позволяет менять его в константных методах
};

int main(){
    std::vector v = {1, 3, -4, -2, 5};
    auto cmp_1 = [](int x, int y){return std::abs(x)<std::abs(y);}; // 1.

    std::sort(v.begin(), v.end(), cmp_1); //компоратор, лямба-функция

    for (auto it: v){
        std::cout<< it << " " << std::endl;
    }


    auto cmp_2 = [](int y){
        if (y%2 == 0){
            return y/2;
        }else{
            return 2*y + 1;
        }
    };
    const int x = cmp_2(1); //2.


    auto cmp_3 = [](int x, int y){
        return x*x < y*y;
    };
    std::set<int, decltype(cmp_3)> s(cmp_3);    // первое - что он хранит, второе - компоратор (как сортировать)
                                                // decltype вычисляет значение
                                                // у set нет дефолтного конструктора, надо задать ему
    s.insert(-2);
    s.insert(1);
    s.insert(-3);
    for (auto it: s){
        std::cout<< it << " " << std::endl;
    }

    //замеч: у каждой лямбды на самом деле разный тип (даже если они буквально одинаковы во всём, кроме названия)

    []{}; //3.



    auto cmp_4 = [](int& x) -> decltype(auto) { // 4.
        ++x;
        return x;
    };
    int y = 0;
    int& z = cmp_4(y);
    std::cout << y << std::endl;


    []{std::cout<< "Hello, world!\n";}(); // 5.


    //хочу, чтобы точки отсортировались по удалению от фиксированной
    std::vector vect = {1,2,3,4,-5};
    const int c = 3;
    std::sort(vect.begin(), vect.end(), [c](int x, int y){ // 6.
        return (x-c)*(x-c) + (y-c)*(y-c);
    });
    for (auto it: vect){
        std::cout << it << " ";
    }
    std::cout << std::endl;


    std::vector vector = {"abcdef", "defeg", "bdag"};
    std::string sub = "def";
    auto it_it = std::find_if(vector.begin(), vector.end(), [sub](const std::string& str){ // чтобы избежать сильного 
                                                         //копирования строки лучше принимать константной ссылкой
        return str.find(sub) != std::string::npos;
    });
    std::cout << *it_it << std::endl;

    sub += 'a';
    auto it_it_it = std::find_if(vector.begin(), vector.end(), [&sub](const std::string& str){ // 7.
        return str.find(sub) != std::string::npos;
    });
    std::cout << *it_it_it << std::endl;


    // можно писать [captured = sub] <- по сути переобозначение
    //              [&captured = std::as_const(sub)] <- костыль, дающий брать по константной ссылке


    std::unique_ptr<int> ptr = std::make_unique<int>(42); //про unique_ptr
    auto l = [ptr = std::move(ptr)](){
        std::cout << *ptr << std::endl;
    };
    l();


    int r = 3;
    int t = 4;
    auto cmp_8 = [r, &t](int x, int y) mutable -> int {return (x-r)*(x-y);};
    //список захвата это, по сути, поля нашего поля-лямбды. для этого мы пишем mutable
    std::set<int, decltype(cmp_8)> s(cmp_8); 

    // если давать в аргументы переменные через ссылки, то только через константные: const int& x

    //можно написать [=] и тогда захватятся все переменные, что используются внутри лямбды
    //аналогично [&], тогда все по ссылкам.
}

// 1. лямбда-функцию можно сохранить и потом использовать по имени
//    при этом тип лямбы нам никогда не известен -> всегда лямбда
// 2. можно константы (которые от чего-то зависят) объявлять через лямбду-функцию
//    это условно функция, которую можно заранее не объявлять, а вставить по месту требования. НО: это не функция.
// 3. у лямбды может не быть аргументов и выполнения. Если нет аргументов, можно их пропускать
// 4. можно так же указывать, какой тип возвращается. Можно сказать ему, чтобы сам думал
//    не хватает просто "auto",  Если я хочу auto с ссылкой, то auto&. decltype же смотрит возвращаемое значение в коде (строка 50)
// 5. если добавить () в конце, то оно вызовется сразу
// 6. "захват": можно дать в лямбду-функцию переменную
//    однако захваченные перемменные нельзя менять внутри кода лямбды-функции ("переменная только для чтения")
// 7. если передавать по ссылке, то значение можно менять (и внутри, и снаружи)