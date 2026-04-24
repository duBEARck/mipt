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

void bubble(Node* ptr, unsigned N){
    Node*current = ptr;
    for (unsigned j=0; j < N-1; ++j){
        current = ptr;
        for (unsigned i=0; i<N-1; ++i){
            if(current->key > current->next->key){
                unsigned swapped = current->key;
                current->key = current->next->key;
                current->next->key = swapped;
            }
            current = current->next;
        }
    }
}

unsigned check(unsigned number, Node* size){
    unsigned count = 0;
    while (number != 0){
        if (number / size->key > 0){
            ++count;
            number -= size->key;
            Node* deletion = size;
            if (size->next == nullptr){
                return count;
            }
            size = size->next;
            delete deletion;
        }else{
            break;
        }
    }
    destroy_list(size);
    return count;
}



int main(){
    unsigned number;
    unsigned k;
    std::cin>>number>> k;
    unsigned a;
    std::cin>>a;
    Node* ptr = new Node{a,nullptr};
    Node*current = ptr;
    for(unsigned i=0; i<k-1; ++i){
        std::cin>>a;
        Node* new_ptr = new Node{a,nullptr};
        current->next = new_ptr;
        current = current->next;
    }
    bubble(ptr, k);
    std::cout<<check(number, ptr)<<std::endl;
    return 0;
}