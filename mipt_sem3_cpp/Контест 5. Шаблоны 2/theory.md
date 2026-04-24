Проблемы указателей:
1) Надо сделать за new и delete (утечки памяти)
2) Если объявляли new, то delete
   Если объявляли new[], то delete[]
3) если там просто дали *ptr, мы не знаем, ни как его разыменовывать, ни как его удалять

template<typename T> //чтобы не создавать для каждого типа свой класс, делаем шаблонный класс
class ScopePtr{
private:
    T* m_ptr;
public:
    ScopePtr(): m_ptr{nullptr} {};
    ScopePtr(T*ptr): m_ptr{ptr}{}; //вызов: ScopePtr(new MyClass)
    ~ScopePtr(){
        delete m_ptr;
    }
    //копирование запрещаем (проблемы с двойным удалением и проч.)

    operator bool() const{
        return (nullptr == m_ptr);
    }
    T& operator *() {return *m_ptr;} //если хотим менять объект по 
    const T& operator *() const {return *m_ptr;} //если тип константный

    operator ->() const {return m_ptr;}

    void reset(T* ptr){
        delete m_ptr;
        m_ptr = ptr;
    }
    T* get() const{return m_ptr;}
};

замеч
myClass& a = MyClass(); <- так нельзя (ссылка на временный объект)
r_value ссылка:

надо в конструкторах дописать:
ScopePtr(ScopePtr&&other) m_ptr{other.m_ptr}{  //движение move-ctor
    other.m_ptr = nullptr;
}
ScopePtr& (ScopePtr&&other) {  //
    other.m_ptr = nullptr;
    return *this;
}

//оффтоп:
если функция принимает T,   а мы даём ей int&,  то T = int&
если функция принимает T&,  а мы даём ей int&,  то T = int
если функция принимает T&&, а мы даём ей int,   то T = int&&
                                         int&,  то T = int&
                                         int&&, то T = int&&
поэтому  T&& это в каком-то смысле универсальная ссылка


remove_ref_t<T> move(T&& arg){
    return static_cast<remove_ref_t<T>&&>(arg); //всё приводим к универсальной ссылке
}


template<typename T>
struct remove_ref{
    using type = T;
};
template<typename T>
struct remove_ref<T&>{
    using type = T;
}
template<typename T>
struct remove_ref<T&&>{
    using type = T;
}


массив:

template<typename T>
class ScopePtr<T[]>{
    ~ScopePtr(){
        delete[] ptr;
    }
}

T& operator[](size_t idx) const{
    return *(m_ptr + i)
}

Переменное число аргументов для функции
template<typename T>, typename...Args>   //про три точки: буквально так и надо писать: переменное количество арг (ellipsis)
ScopePtr<> make_scopeptr(Args&&...args){ //здесь тоже буквально три точки и надо писать
    return ScopePtr<T>(new T(args ...));
}
новая функция: T(forward<Args>(args)...) когда мы написали какие-то аргументы, у них появились имена (даже если это были временные штуки). Такая функция нужна, чтобы оставить ссылки такими, какие были

вызов:
A(int)
B(int, float)
C(const A&, B)

make_scopeptr<A>(42);
             <B>(42, 3.14);