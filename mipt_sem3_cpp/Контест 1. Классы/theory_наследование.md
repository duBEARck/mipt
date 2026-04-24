struct S{
    public:
    ~S(*номер аргумента*){} //деструктор. можно также писать ~S(*номер аргумента*) = default
};

//зачем? Пусть у нас есть
struct String{
private:
    char*data;
    unsigned size;
public:
    String(const char* str);
    String(int n, char c);
    String(const String&other): 
        data(oher.data),
        size(other.size) {}
    ~String() { //чтобы очистить ту память, что мы временно выделили. Можно, например, также отслеживать время жизни и проч
        delete[]data;
    } //после освобождения памяти к этому объекту лучше не обращаться (неопределённое поведение)
};

Правило трёх: если вы вручную объявляется конструктор копирования, то нужно реализовать все три: (copy-ctor, copy-assigment, dtor)
т.е. S s1 = s1; s1 = s2 и удаление (копирование, присваивание).



Пример
Cat: move, eat
Dog: move, eat
Duck: move, eat
тогда можно создать класс Animal и их всех в через него определить

class Animal{
public:
    void move();
};

class Cat: public Animal{ //если написать private, то "снаружи не будут знать, что Cat наследуется от Animal"

}

новая штука: protected
дочерние классы смогут наследовать pub и prot, но не priv

        inherit modifier: (то есть как мы наследуем класс)
            public
                access modifier: (то есть как записано в изначальном классе)
                    pub -> pub
                    priv -> -
                    prot -> prot
            private
                access modifier:
                    pub -> -
                    priv -> -
                    prot -> private
            protected
                access modifier:
                    pub -> prot
                    priv -> priv
                    prot -> prot
        по сути каждый раз берётся самое строгое условие

При наследовании предустановлена операция возврата к базовому классу:
    Animal* a = new Cat;
    то есть возмётся та часть Cat, которая является Animal
    Animal & a = c;

пример: A и дочернее B
    B b;
    A& a = b;
    