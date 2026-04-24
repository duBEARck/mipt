#include <memory>    // для std::unique_ptr, std::make_unique
#include <utility>   // для std::move

template<typename T>
class Grid {
public:
    using value_type = T;
    using size_type = unsigned;

    //операторы и get-еры, что были в условии:
    const T& operator()(size_type y_idx, size_type x_idx) const {
        return data[y_idx * x_size + x_idx];
    }
    T& operator()(size_type y_idx, size_type x_idx) {
    return data[y_idx * x_size + x_idx];
    }
    Grid& operator=(T const& t) {
        size_type total = y_size * x_size;
        for (size_type i = 0; i < total; ++i) {
            data[i] = t;
        }
        return *this;
    }  
    size_type get_y_size() const { return y_size; }
    size_type get_x_size() const { return x_size; }

    //конструкторы, требующиеся в задании:
    Grid(size_type y_size, size_type x_size): y_size(y_size), x_size(x_size){
        data = std::make_unique<T[]>(x_size*y_size);
    }
    Grid(size_type y_size, size_type x_size, T const& t): y_size(y_size), x_size(x_size){
        size_type total = x_size*y_size;
        data = std::make_unique<T[]>(total);
        for (size_type i = 0; i<total; ++i){
            data[i] = t;
        }
    }
    Grid(T const& t): Grid(1, 1, t) {}

    //правило пяти:
    ~Grid() = default; //деструтктор
    Grid(const Grid &other) //конструктор копирования
        : y_size(other.y_size), x_size(other.x_size){
        size_type total = x_size*y_size;
        data = std::make_unique<T[]>(total);
        for (size_type i = 0; i<total; ++i){
            data[i] = other.data[i];
        }
    }
    Grid& operator=(const Grid& other){ //опретор присваивания копированием
        if (this != &other){
            size_type total = other.x_size*other.y_size;
            auto new_data = std::make_unique<T[]>(total);
            for (size_type i = 0; i< total; ++i){
                new_data[i] = other.data[i];
            }
            data = std::move(new_data);
            y_size = other.y_size;
            x_size = other.x_size;
        }
        return *this;
    }
    Grid(Grid&& other) //конструктор перемещения
        : data(std::move(other.data)), x_size(other.x_size), y_size(other.y_size) {
        other.y_size = 0;
        other.x_size = 0;
    }
    Grid& operator=(Grid&& other){ //оператор присваивания перемещением
        if (this != &other){
            data = std::move(other.data);
            y_size = other.y_size;
            x_size = other.x_size;
            other.y_size = 0;
            other.x_size = 0;
        }
        return *this;
    }

private:
    std::unique_ptr<T[]> data;
    size_type x_size, y_size;
 
    //для Задания 2: обращения к элементу через Grid[][]
    class Line{
    public:
        Line(T* start, size_type x_size): line_data(start), x_size(x_size){}

        T& operator[](size_type x_idx){
            return line_data[x_idx];
        }
    private:
        T* line_data;
        size_type x_size;
    };
    class ConstLine{
    public:
        ConstLine(const T* start, size_type x_size): line_data(start), x_size(x_size){}

    const T& operator[](size_type x_idx) const{
        return line_data[x_idx];
    }
    private:
        const T* line_data;
        size_type x_size;
    };
public:
    //Задание 2:
    Line operator[](size_type line_number){
        return Line(&data[line_number*x_size], x_size);
    }
    ConstLine operator[](size_type line_number) const{
        return ConstLine(&data[line_number*x_size], x_size);
    }
};

//проверка второго задания из условия:
#include <cassert>
int main() {
    Grid<float> g(3, 2, 0.0f);
    assert(3 == g.get_y_size());
    assert(2 == g.get_x_size());

    using gsize_t = Grid<float>::size_type;

    for(gsize_t y_idx = 0; y_idx != g.get_y_size(); ++y_idx)
        for(gsize_t x_idx = 0; x_idx != g.get_x_size(); ++x_idx)
            assert(0.0f == g[y_idx][x_idx]);

    for(gsize_t y_idx = 0; y_idx != g.get_y_size(); ++y_idx)
        for(gsize_t x_idx = 0; x_idx != g.get_x_size(); ++x_idx)
            g[y_idx][x_idx] = 1.0f;

    for(gsize_t y_idx = 0; y_idx != g.get_y_size(); ++y_idx)
        for(gsize_t x_idx = 0; x_idx != g.get_x_size(); ++x_idx)
            assert(1.0f == g(y_idx, x_idx));
    return 0;
}