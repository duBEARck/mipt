#include <iostream>
#include <sstream>

struct BMine {
    unsigned income;   // ожидаемый доход от разработки бериниума в этом зале
    BMine *next_cham;  // указатель на информацию о следующем зале
};

// функция чтения данных из карты 
BMine* read_mine(std::istream &is) {
    unsigned N;
    is >> N;
    BMine *mine = nullptr;
    for (unsigned cnt = 0; cnt != N; ++cnt) {
        auto cham = new BMine{0, nullptr};
        if (nullptr == mine) {
            cham->next_cham = cham;
        }
        else {
            cham->next_cham = mine->next_cham;
            mine->next_cham = cham;
        }
        mine = cham;
        is >> cham->income;
    }
    return mine;
}

// функция освобождения памяти
void erase_mine(BMine *mine) {
    BMine *current = mine;
    while (current != current->next_cham) {
        auto extract = current->next_cham;
        current->next_cham = current->next_cham->next_cham;
        delete extract;
    }
    delete current;
}

unsigned max_income(BMine *mine, unsigned number_of_steps){
    BMine* start = mine->next_cham;
    BMine* current = start;
    unsigned max = 0;
    while(current->next_cham != start){
        unsigned current_max = 0;
        BMine* after_step = current;
        for(unsigned i=0; i<number_of_steps;++i){
            current_max+= (after_step->income);
            after_step = after_step->next_cham;
        }
        if (current_max > max){
            max = current_max;
        }
        current = current->next_cham;
    }
    return max;
}

bool test() {
    std::stringstream mine_description("10 12 3 2 1 0 1 0 0 7 10");
    unsigned const number_of_steps = 5u;
    unsigned const expected = 34u;
    auto mine = read_mine(mine_description);
    auto actual = max_income(mine, number_of_steps);
    erase_mine(mine);
    return actual == expected;  
}

int main(){
    std::cout<<test()<<std::endl;
}