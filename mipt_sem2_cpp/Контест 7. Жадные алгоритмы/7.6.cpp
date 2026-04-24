#include <iostream>

struct Node{
    unsigned start = 0;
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

void remove(Node* prev){
    if (prev->next->next == nullptr){
        Node* deletion = prev->next;
        prev->next = nullptr;
        delete deletion;
    }else{
        Node* deletion = prev->next;
        prev->next = deletion->next;
        delete deletion;
    }
}

unsigned lessons(unsigned N, Node* ptr){
    unsigned count = 0;
    unsigned starting = 0;
    Node* current;
    Node* prev;
    while (N>0){
        if (ptr != nullptr){
            starting = ptr->key;
            --N;
            ++count;
            if (ptr->next != nullptr){
                current = ptr->next;
                prev = ptr;
                for(unsigned i=0; i<=N-1; ++i){
                    if (i>=N){
                        break;
                    }
                    if (current->start < starting){
                        remove(prev);
                        current = prev;
                        --N;
                    }
                    prev = current;
                    current = current->next;

                }
                current = ptr->next;
                delete ptr;
                ptr = current;
            }else{
                delete ptr;
                ptr = nullptr;
            }
        }else{
            return count;
        }
    }
    destroy_list(ptr);
    return count;
}

int main(){
    unsigned N;
    std::cin>>N;
    Node*ptr;
    if (N!= 0){
        unsigned a;
        unsigned b;
        std::cin>>a>>b;
        ptr = new Node{a,b,nullptr};
        Node*current = ptr;
        for(unsigned i=0; i<N-1; ++i){
            std::cin>>a>>b;
            Node* new_ptr = new Node{a,b,nullptr};
            current->next = new_ptr;
            current = current->next;
        }
    }else{
        ptr = nullptr;
    }
    std::cout<<lessons(N, ptr)<<std::endl;
}