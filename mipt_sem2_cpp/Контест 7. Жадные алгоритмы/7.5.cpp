#include <iostream>

struct Node{
    unsigned key = 0;
    Node* next = nullptr;
};

void destroy_list(Node*& head_ref){
    if (head_ref != nullptr){
    if (head_ref -> next != nullptr){
        destroy_list(head_ref->next);
    }
    delete head_ref;
    head_ref = nullptr;
    }
}

int check(unsigned number, unsigned k, Node* cords){
    int count = 0;
    Node*prev;
    Node*current;
    while (number != 0){
        if (number < k){
            return count;
        }
        prev = cords;
        current = cords;
        unsigned minus=0;
        while (current->key > k){
            if (current->next == nullptr){
                return -1;
            }
            prev = current;
            current = current->next;
        }
        minus = current->key;
        prev->next = nullptr;
        if (prev == current){
            if (number-minus > k){
                return -1;
            }else{
                return 1+count;
            }
        }else{
            destroy_list(current);
            ++count;
            number-=minus;
            current = cords;
            while (current->next != nullptr){
                current->key -= minus;
                current = current->next;
            }
            current->key -= minus;
        }
    }
    return count;
}



int main(){
    unsigned N;
    unsigned k;
    unsigned s;
    std::cin>>N>>k>>s;
    Node*ptr;
    if (s!= 0){
        unsigned a;
        std::cin>>a;
        ptr = new Node{a,nullptr};
        for(unsigned i=0; i<s-1; ++i){
            std::cin>>a;
            Node* new_ptr = new Node{a,ptr};
            ptr = new_ptr;
        }
    }else{
        ptr = nullptr;
    }
    std::cout<<check(N, k, ptr)<<std::endl;
    return 0;
}