#include <iostream>

struct Node{
    int key=0;
    Node* prev=nullptr;
    Node* next=nullptr;
};
struct List{
    size_t size=0;
    Node* HEAD=nullptr;
    Node* TAIL=nullptr;
    Node* NIL=nullptr;
};

List* create_empty_list(){
    List* list = new List;
    Node* ptr = new Node;
    list->NIL = ptr;
    list->NIL->prev = list->NIL;
    list->NIL->next = list->NIL;
    list->HEAD = list->NIL;
    list->TAIL = list->NIL;
    return list;
}

List* push_front(List* list_ptr, int new_key) {
    if (list_ptr == nullptr) {
        list_ptr = create_empty_list();
    }
    Node* ptr = new Node();
    ptr->key = new_key;

    if (list_ptr->HEAD == list_ptr->NIL) {
        list_ptr->HEAD = ptr;
        list_ptr->TAIL = ptr;
        ptr->prev = list_ptr->NIL;
        ptr->next = list_ptr->NIL;
    } else {
        ptr->next = list_ptr->HEAD;
        ptr->prev = list_ptr->NIL;
        list_ptr->HEAD->prev = ptr;
        list_ptr->HEAD = ptr;
    }

    list_ptr->size++;
    return list_ptr;
}

List* insert_after(List* list_ptr, Node* prev_ptr, int new_key){
    if (list_ptr == nullptr or prev_ptr == nullptr) {
        return list_ptr;
    }
    Node* ptr = new Node{};
    ptr->key = new_key;
    if (prev_ptr == list_ptr->NIL){
        ptr->next = list_ptr->NIL;
        ptr->prev = list_ptr->NIL;
        list_ptr->HEAD = ptr;
        list_ptr->TAIL = ptr;
    }else{
        ptr->prev = prev_ptr;
        if (prev_ptr->next == list_ptr->NIL){
            prev_ptr->next = ptr;
            ptr->next = list_ptr->NIL;
            list_ptr->TAIL = ptr;
        }else{
            ptr->next = prev_ptr->next;
            prev_ptr->next->prev = ptr;
            prev_ptr->next = ptr;
        }
    }
    list_ptr->size++;
    return list_ptr;
}

List* push_back(List* list_ptr, int new_key){
    list_ptr = insert_after(list_ptr, list_ptr->TAIL, new_key);
    return list_ptr;
}

void print_list(const List* list_ptr){
    if (list_ptr == nullptr){
        std::cout<<std::endl;
    }else{
        Node* ptr = list_ptr->HEAD;
        if (ptr != list_ptr->NIL){
            std::cout<<ptr->key;
            ptr = ptr->next;
        }
        for (size_t i=0; i < (list_ptr->size)-1; ++i){
            std::cout<<" "<<ptr->key;
            ptr = ptr->next;
        }
        std::cout<<std::endl;
    }
}

void clear_list(List* list_ptr){
    if (list_ptr != nullptr){
        Node* ptr = list_ptr->HEAD;
        while(ptr != list_ptr->NIL){
            Node* current = ptr;
            ptr = ptr->next;
            delete current;
        }
        list_ptr->size = 0;
        list_ptr->HEAD = list_ptr->NIL;
        list_ptr->TAIL = list_ptr->NIL;
    }
}

void destroy_list(List* list_ptr){
    if (list_ptr != nullptr){
        clear_list(list_ptr);
        delete list_ptr->NIL;
        delete list_ptr;
    }
}

void remove_key(List* list_ptr, int key){
    if (list_ptr != nullptr){
        Node* ptr = list_ptr->HEAD;
        while(ptr!= list_ptr->NIL){
            if (ptr->key == key){
                break;
            }
            ptr = ptr->next;
        }
        if (ptr != list_ptr->NIL){
            if (ptr->prev == list_ptr->NIL){
                if (ptr->next == list_ptr->NIL){
                    list_ptr->HEAD = list_ptr->NIL;
                    list_ptr->TAIL = list_ptr->NIL;
                }else{
                    ptr->next->prev = list_ptr->NIL;
                    list_ptr->HEAD = ptr->next;
                }
            }else{
                if (ptr->next == list_ptr->NIL){
                    ptr->prev->next = list_ptr->NIL;
                    list_ptr->TAIL = ptr->prev;
                }else{
                    ptr->prev->next = ptr->next;
                    ptr->next->prev = ptr->prev;
                }
            }
            delete ptr;
            --list_ptr->size;
        }
    }
}

Node* find_key(List* list_ptr, int key){
    Node* ptr = list_ptr->HEAD;
    while (ptr != list_ptr->NIL){
        if (ptr->key == key){
            return ptr;
        }
        ptr = ptr->next;
    }
    return list_ptr->NIL;
}
using std::cout;
using std::endl;


int main() {
    List* list = create_empty_list();
    push_back(list, 0);
    push_back(list, 1);
    push_back(list, 2);
    remove_key(list, 2);
    if (list->TAIL->key == 1) {
      cout << "OK" << endl;
    }
    return 0;
  }