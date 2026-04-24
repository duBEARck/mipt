#include <iostream>

bool can_place_musicians(bool *begin, bool *past_the_last, unsigned M) {
    unsigned count = 0;
    if (*begin and (begin+1 != past_the_last) and *(begin+1)){
        count = 1;
        (*(begin+1) = false);
    }
    for (bool *i = begin+1; i != past_the_last; ++i) {
        if (*i){
            if ((i+1)!= past_the_last and *(i+1)){
                if ((i+2)== past_the_last or *(i+2)){
                    ++count;
                }
                *(i+1) = false;
            }
        }
    }
    return count == M;
}
int main(){
    unsigned const N = 4;
    bool rooms[N];

    std::cin >> std::boolalpha;
    for (unsigned i = 0; i != N; ++i)
        std::cin >> rooms[i];

    unsigned M;
    std::cin >> M;

    std::cout << can_place_musicians(rooms, rooms + 4, M)<<std::endl;
}