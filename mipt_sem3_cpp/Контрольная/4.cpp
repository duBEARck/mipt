enum class CellState {A, B};

struct Cell {
    virtual void flip() = 0;
    virtual CellState current() const = 0;
    virtual ~Cell() { }
};

void bulk_flip(Cell **begin_cells, Cell **end_cells) {
    for (auto it = begin_cells; it != end_cells; ++it)
    (*it)->flip();
}


class ABLoopCell : public Cell {
private:
    CellState state;
public:
    explicit ABLoopCell(CellState initial_state) : Cell(), state(initial_state) {}
    
    void flip() override {
        if (state == CellState::A) {
            state = CellState::B;
        } else {
            state = CellState::A;
        }
    }
    
    CellState current() const override {
        return state;
    }
    
    ABLoopCell(const ABLoopCell&) = delete;
    ABLoopCell& operator=(const ABLoopCell&) = delete;
};

class ABDeadCell : public Cell {
private:
    CellState state;
public:
    explicit ABDeadCell(CellState initial_state) : Cell(), state(initial_state) {}
    
    void flip() override {
        if (state == CellState::A) {
            state = CellState::B;
        }
    }
    
    CellState current() const override {
        return state;
    }
    
    ABDeadCell(const ABDeadCell&) = delete;
    ABDeadCell& operator=(const ABDeadCell&) = delete;
};

class BADeadCell : public Cell {
private:
    CellState state;
public:
    explicit BADeadCell(CellState initial_state) : Cell(), state(initial_state) {}
    
    void flip() override {
        if (state == CellState::B) {
            state = CellState::A;
        }
    }
    
    CellState current() const override {
        return state;
    }
    
    BADeadCell(const BADeadCell&) = delete;
    BADeadCell& operator=(const BADeadCell&) = delete;
};