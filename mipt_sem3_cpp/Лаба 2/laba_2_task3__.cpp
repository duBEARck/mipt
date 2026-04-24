#include <memory>    // для std::unique_ptr, std::make_unique
#include <array>
#include <cassert>

template<typename T, unsigned N>
class Grid;

//специализация для N = 1
template<typename T>
class Grid<T, 1> {
private:
    std::unique_ptr<T[]> data;
    int size;

public:
    using value_type = T;
    using size_type = int;

    Grid() : size(0), data(nullptr) {}

    Grid(int size, const T& value) 
        : size(size) {
        data = std::make_unique<T[]>(size);
        for (int i = 0; i < size; ++i) {
            data[i] = value;
        }
    }

    Grid(const T& value) : Grid(1, value) {}

    T& operator()(int idx) {
        return data[idx];
    }

    const T& operator()(int idx) const {
        return data[idx];
    }

    T& operator[](int idx) {
        return (*this)(idx);
    }

    const T& operator[](int idx) const {
        return (*this)(idx);
    }

    int get_size() const { return size; }
};

template<typename T, unsigned N>
class Grid {
private:
    std::unique_ptr<T[]> data;          
    std::array<int, N> dimensions;

    template<typename U, unsigned M>
    friend class Grid;

    int volume() const {
        int result = 1;
        for (int i = 0; i < N; ++i) { 
            result *= dimensions[i];       
        }
        return result;
    }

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

    Grid() : dimensions{}, data(nullptr) {}

    template<typename... Dims>
    Grid(const T& t, Dims&&... dims)
        : Grid(std::array<int, N>{static_cast<size_type>(dims)...}, t) {
        static_assert(sizeof...(Dims) == N, "Number of dimensions must match");
    }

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

    Grid<T, N-1> operator[](size_type idx) const {
        Grid<T, N-1> slice;
        
        for (size_type i = 1; i < N; ++i) {
            slice.dimensions[i-1] = dimensions[i];
        }
            
        size_type slice_volume = 1;
        for (size_type i = 1; i < N; ++i) {
            slice_volume *= dimensions[i];
        }

        slice.data = std::make_unique<T[]>(slice_volume);
        for (size_type i = 0; i < slice_volume; ++i) {
            slice.data[i] = data[idx * slice_volume + i];
        }
        
        return slice;
    }
};

int main() {
    Grid<float, 3> const g3(1.0f, 2, 3, 4);
    assert(1.0f == g3(1, 1, 1));
    
    Grid<float, 2> g2(2.0f, 2, 5);
    assert(2.0f == g2(1, 1));
    
    g2 = g3[1];
    assert(1.0f == g2(1, 1));
    
    return 0;
}