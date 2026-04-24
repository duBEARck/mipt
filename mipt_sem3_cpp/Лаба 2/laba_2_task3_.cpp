#include <memory>
#include <array>
#include <cassert>
#include <utility>

// Forward declaration основного шаблона
template<typename T, size_t N>
class Grid;

// Специализация для N = 1
template<typename T>
class Grid<T, 1> {
private:
    std::unique_ptr<T[]> data;
    size_t size;

public:
    using value_type = T;
    using size_type = size_t;

    // Конструктор по умолчанию
    Grid() : size(0), data(nullptr) {}

    // Конструктор для 1D сетки
    Grid(size_t size, const T& value) : size(size) {
        data = std::make_unique<T[]>(size);
        for (size_t i = 0; i < size; ++i) {
            data[i] = value;
        }
    }

    // Конструктор для 1x1 сетки
    Grid(const T& value) : Grid(1, value) {}

    // Доступ к элементу
    T& operator()(size_t idx) { 
        return data[idx]; 
    }
    
    const T& operator()(size_t idx) const { 
        return data[idx]; 
    }

    // Оператор [] для 1D сетки возвращает элемент
    T& operator[](size_t idx) { 
        return (*this)(idx); 
    }
    
    const T& operator[](size_t idx) const { 
        return (*this)(idx); 
    }

    size_t get_size() const { 
        return size; 
    }
};

// Основной шаблон для N-мерной сетки (N > 1)
template<typename T, size_t N>
class Grid {
private:
    std::unique_ptr<T[]> data;
    std::array<size_t, N> dimensions;

    // Общий объём (количество элементов)
    size_t volume() const {
        size_t result = 1;
        for (size_t dim : dimensions) {
            result *= dim;
        }
        return result;
    }

    // Вычисление линейного индекса
    size_t calculate_index(const std::array<size_t, N>& indices) const {
        size_t index = 0;
        size_t stride = 1;
        
        // Начинаем с последнего измерения
        for (size_t i = N; i > 0; --i) {
            size_t dim_idx = i - 1;
            index += indices[dim_idx] * stride;
            stride *= dimensions[dim_idx];
        }
        return index;
    }

    // Приватный конструктор из массива размеров
    Grid(const std::array<size_t, N>& dims, const T& value) : dimensions(dims) {
        data = std::make_unique<T[]>(volume());
        for (size_t i = 0; i < volume(); ++i) {
            data[i] = value;
        }
    }

public:
    using value_type = T;
    using size_type = size_t;

    // Конструктор по умолчанию
    Grid() = default;

    // Конструктор с N размерами + 1 значение
    template<typename... Dims>
    Grid(Dims... dims, const T& value) : Grid({static_cast<size_t>(dims)...}, value) {
        static_assert(sizeof...(Dims) == N, "Number of dimensions must match template parameter N");
    }

    // Доступ к элементу по N координатам
    template<typename... Idxs>
    T& operator()(Idxs... idxs) {
        static_assert(sizeof...(Idxs) == N, "Number of indices must match dimension N");
        std::array<size_t, N> indices = {{static_cast<size_t>(idxs)...}};
        return data[calculate_index(indices)];
    }

    template<typename... Idxs>
    const T& operator()(Idxs... idxs) const {
        static_assert(sizeof...(Idxs) == N, "Number of indices must match dimension N");
        std::array<size_t, N> indices = {{static_cast<size_t>(idxs)...}};
        return data[calculate_index(indices)];
    }

    // Оператор [] возвращает (N-1)-мерную сетку
    Grid<T, N-1> operator[](size_t idx) const {
        static_assert(N > 1, "Cannot slice 1D grid");
        
        // Создаём (N-1)-мерную сетку
        Grid<T, N-1> slice;
        for (size_t i = 0; i < N-1; ++i) {
            slice.dimensions[i] = dimensions[i+1];
        }
        
        // Размер одного среза
        size_t slice_size = 1;
        for (size_t i = 1; i < N; ++i) {
            slice_size *= dimensions[i];
        }
        
        // Выделяем память и копируем данные
        slice.data = std::make_unique<T[]>(slice_size);
        size_t offset = idx * slice_size;
        for (size_t i = 0; i < slice_size; ++i) {
            slice.data[i] = data[offset + i];
        }
        
        return slice;
    }

    // Дружественный доступ для других специализаций Grid
    template<typename U, size_t M>
    friend class Grid;
};

// Тест из задания
int main() {
    Grid<float, 3> const g3(2, 3, 4, 1.0f);
    assert(1.0f == g3(1, 1, 1));
    
    Grid<float, 2> g2(2, 5, 2.0f);
    assert(2.0f == g2(1, 1));
    
    g2 = g3[1];
    assert(1.0f == g2(1, 1));
    
    return 0;
}