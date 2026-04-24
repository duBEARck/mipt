#include <iostream>

struct Node{
    unsigned key;
    Node* next = nullptr;
};

int main(){
    unsigned N;
    std::cin>>N;
    std::cin.ignore();
    char (*names)[100] = new char[N][100];

    Node* ptr = new Node{0, nullptr};
    char c;
    unsigned i = 0;
    while ((c = std::getchar()) != '\n' and c != '\0') {
        names[0][i] = c;
        ++i;
    }
    names[0][i] = c;

    Node* current = ptr;
    for (unsigned number=1; number<N; ++number){
        i=0;
        Node* new_ptr = new Node{number, nullptr};
        while ((c = std::getchar()) != '\n' and c != '\0') {
            names[number][i] = c;
            ++i;
        }
        names[number][i] = c;
        current->next = new_ptr;
        current = new_ptr;
        if (number == N-1){
            new_ptr->next = ptr;
        }
    }
    if (N == 1){
        ptr->next = ptr;
    }
    unsigned k;

    std::cin>>k;
    std::cin.ignore();
    unsigned follow=0;

    while ((c = std::getchar()) != '\n' and c != '\0') {
        i=0;
        unsigned count = 0;
        while (count != 1){
            count = 0;
            for(unsigned j=0; j<N; ++j){
                if (names[j][i] ==  c){
                    count += 1;
                    follow = j+1;
                }
            }
            ++i;
        }
    }
    
    unsigned loh=k;
    i=1;
    current = ptr;
    while (loh != follow){
        for (unsigned j=0; j<N+k-2; ++j){
            current = current->next;
        }
        ptr = current->next;
        loh = ptr->key +1;
        current->next = ptr->next;
        delete ptr;
        ++i;
        --N;
        if (N == 0){
            break;
        }
        current = current->next;
    }
    if (i>1){
        --i;
    }
    std::cout<<i<<std::endl;
    for (unsigned j=0; j<N; ++j){
        ptr=current->next;
        delete current;
        current = ptr;
    }
    delete[] names;
}