#include <iostream>

class S{
public: //надо объявлять public, а иначе конструктор в привате
    S() : S(0,0) {}

    S(int x)
        : x{x}{
        std::cout << "Filled x with value: " << x << std::endl;
        }

    S(int x, int y) 
        : x{x}, y{y} { //важен порядок
        std::cout<<__PRETTY_FUNCTION__<<std::endl; //он покажет, что принял
    }

    int get_x() const{ return x; }
    int get_y() const{ return y; }

    void set_x(int newValue) {x = newValue; }
    void set_y(int newValue) {y = newValue; }
    //что делает const: 1) мы говорим, что мы не меняем внутренности (то есть поля)
    //                  2) мы можем выводить и константы и изменяющиеся штуки

private:
    int x;
    int y;
};

std::ostream& operator<<(std::ostream& os, const S& s) {
    os << "(" << s.get_x() << ", " << s.get_y() << ")";
    return os;
}

std::istream& operator>>(std::istream& is, S& s){
    int x,y;
    is >> x,y;
    s.set_x(x);
    s.set_y(y);
    return is; 
    //просто is >> s нельзя сделать, ибо он вызывает сам себя -> рекурсия
}

int main() {
    S s0{};
    S s{1};
    S s1{1,2};
    //замеч: для дефолтного конструктора (без агрументов) используем:
    //S s ( а не S s() )
    // Также можно использовать {}

    std::cout<< s1 << std::endl;
    std::cin >> s0;
}


class S1 {
public:
    S1(const S1& other) : x(other.x), y(other.y) {} //здесь можно обращаться на прямую, так как это точно такой же класс
private:
    int x;
    int y;  
};