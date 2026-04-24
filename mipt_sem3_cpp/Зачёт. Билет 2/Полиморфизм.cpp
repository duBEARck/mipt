// Основы ООП на С++ 2.


// Обобщённые алгоритмы на основе полиморфизма подтипов.
// Наследование: статическое и динамическое связывание, ключевые слова virtual и override.
// Модификатор доступа protected. Модификаторы доступа при расширении класса (наследовании).



#include <iostream>
#include <random>

class ADice{   //абстрактный класс с чисто виртуальными методами
public:
    virtual int roll() = 0;  //обобщённая функция


    void nonVirtual() { std::cout << "ADice::nonVirtual\n"; }
    virtual void virtualFunc() { std::cout << "ADice::nonVirtual\n";roll(); }


    virtual ~ADice() {}
};

class Dice: virtual public ADice{
public:
    Dice(unsigned max, unsigned seed):
        max(max), dstr(1, max), reng(seed) {}

    int roll() override{  //реализация для конкретного наследника
        std::cout<<__PRETTY_FUNCTION__ << std::endl;
        return dstr(reng);
    }


    // void nonVirtual() { std::cout << "Dice::nonVirtual\n"; }
    // void virtualFunc() override { std::cout << "Dice::virtualFunc\n"; }


    ~Dice() {}
private:
    unsigned max;
    std::uniform_int_distribution<unsigned> dstr;
    std::default_random_engine reng;
};



class ThreeDicePool: virtual public ADice{
public:
    ThreeDicePool(unsigned max, unsigned seed_1, unsigned seed_2, unsigned seed_3):
        d1(max, seed_1), d2(max, seed_2), d3(max, seed_3) { }
    int roll() override{
        return d1.roll() + d2.roll() + d3.roll();
    }
protected:
    ~ThreeDicePool() {}
private:
    Dice d1, d2, d3;
};



int main(){
    ADice* d1 = new Dice(6,1);
    ThreeDicePool* d2 = new ThreeDicePool(6, 1, 5, 16);
    
    d1->nonVirtual();
    d1->virtualFunc();

    std::cout << d1->roll() << " " << d2->roll() << std::endl; 
    delete d1;
}



// дочерние классы смогут наследовать pub и prot, но не priv
//
//         inherit modifier: (то есть как мы наследуем класс)
//             public
//                 access modifier: (то есть как записано в изначальном классе)
//                     pub -> pub
//                     priv -> -
//                     prot -> prot
//             private
//                 access modifier:
//                     pub -> private
//                     priv -> -
//                     prot -> private
//             protected
//                 access modifier:
//                     pub -> prot
//                     priv -> -
//                     prot -> prot
//
//         по сути каждый раз берётся самое строгое условие