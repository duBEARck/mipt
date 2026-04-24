#include <memory>    // для std::unique_ptr, std::make_unique
#include <array>

template<typename T, unsigned N>
class Grid;

//специализация для N = 1
template<typename T>
class Grid<T, 1> {
private:
    std::unique_ptr<T[]> data;
    unsigned size;

public:
    using value_type = T;

    Grid(unsigned size, const T& value) 
        : size(size) {
        data = std::make_unique<T[]>(size);
        for (unsigned i = 0; i < size; ++i) {
            data[i] = value;
        }
    }

    Grid(const T& value) : Grid(1, value) {}

    T& operator()(unsigned idx) {
        return data[idx];
    }

    const T& operator()(unsigned idx) const {
        return data[idx];
    }

    T& operator[](unsigned idx) {
        return (*this)(idx);
    }

    const T& operator[](unsigned idx) const {
        return (*this)(idx);
    }

    unsigned get_size() const { return size; }
};

template<typename T, unsigned N>
class Grid {
private:
    std::unique_ptr<T[]> data;          
    std::array<int, N> dimensions;   // размер по каждому из измерений

    int volume() const {
        int result = 1;
        for (int i = 0; i < N; ++i) { 
            result *= dimensions[i];       
        }
        return result;
    }

    //для вычисления реального индекса (в одномерном массиве) на основе индексации в N-мерном массиве
    int real_index(const std::array<int, N>& indices) const {
        int index = 0;
        int step = 1;
        
        for (int i = N; i > 0; --i) {
            index += indices[i-1] * step;
            step *= dimensions[i-1];
        }
        return index;
    }

    Grid(const std::array<int, N>& dims, const T& t)
        : dimensions(dims) {
        data = std::make_unique<T[]>(volume());
        for(int i = 0; i < volume(); ++i){
            data[i] = t;
        }
    }
public:
    using value_type = T;
    using size_type = int;

    template<typename... Dims>
    Grid(Dims... dims, const T& t)
        : Grid({static_cast<size_type>(dims)...}, t) {}

    template<typename... Idxs>
    T& operator()(Idxs... idxs) {
        std::array<size_type, N> indices = {{static_cast<size_type>(idxs)...}};
        return data[real_index(indices)];
    }
    template<typename... Idxs>
    const T& operator()(Idxs... idxs) const {
        std::array<size_type, N> indices = {{static_cast<size_type>(idxs)...}};
        return data[real_index(indices)];
    }

    Grid<T, N-1> operator[](size_type idx) const{
        Grid<T, N-1> slice;
        for (size_type i = 1; i < N; ++i){
            slice.dimensions[i-1] = dimensions[i];
        }
            
        size_type slize_volume = 1;
        for (size_type i = 1; i < N; ++i){
            slize_volume *= dimensions[i];
        }

        slice.data = std::make_unique<T[]> (slize_volume);
        for (size_type i = 0; i < slize_volume; ++i){
            slice.data[i] = data[idx*slize_volume + i];
        }
        return slice;
    }
};

#include <cassert>
int main() {
    Grid<float, 3> const g3(2, 3, 4, 1.0f);
    assert(1.0f == g3(1, 1, 1));
    
    Grid<float, 2> g2(2, 5, 2.0f);
    assert(2.0f == g2(1, 1));
    
    g2 = g3[1];
    assert(1.0f == g2(1, 1));
    
    return 0;
}