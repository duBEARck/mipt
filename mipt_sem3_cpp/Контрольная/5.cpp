template <typename state_t>
struct Cell {
    virtual void flip() = 0;
    virtual state_t current() const = 0;
    virtual ~Cell() { }
};

#include <memory>
#include <iostream>

template <typename state_t>
class LoggingCell : public Cell<state_t> {
private:
    std::ostream& output_stream;  // "журнал" для записи (логирование)
    std::unique_ptr<Cell<state_t>> wrapped_cell; //клетка

public:
    LoggingCell(std::ostream& os, std::unique_ptr<Cell<state_t>> cell)
        : output_stream(os), wrapped_cell(std::move(cell)) {}


    void flip() override {
        state_t old_state = wrapped_cell->current();
        wrapped_cell->flip();                        
        state_t new_state = wrapped_cell->current();
        
        // Записываем в журнал: [было > стало]
        output_stream << "[" << old_state << " > " << new_state << "]";
    }

    state_t current() const override {
        return wrapped_cell->current();
    }
};


template <typename state_t>
std::unique_ptr<Cell<state_t>> wrap_into_logger(std::ostream& os, std::unique_ptr<Cell<state_t>> cell) {
    return std::make_unique<LoggingCell<state_t>>(os, std::move(cell));
}