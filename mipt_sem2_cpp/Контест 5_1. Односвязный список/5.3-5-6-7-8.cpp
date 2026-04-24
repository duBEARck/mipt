#include <iostream>

struct Node{
    int key;
    Node*next;
};

void push_back(Node*& head_ref, int new_data){
    Node* ptr = head_ref;
    if (ptr != nullptr){
        while (ptr->next != nullptr) {
            ptr = ptr->next;
        }
        Node* new_node = new Node();
        *new_node = {new_data, nullptr};
        *ptr = {ptr->key, new_node};
    }else{
        Node* new_node = new Node();
        *new_node = {new_data, nullptr};
        head_ref = new_node;
    }

}

void destroy_list(Node*& head_ref){
    if (head_ref != nullptr){
    if (head_ref -> next != nullptr){
        destroy_list(head_ref->next);
    }
    delete head_ref;
    head_ref = nullptr;
    }
}

void print_list(Node* head_ptr){
    if (head_ptr == nullptr){
        std::cout<<std::endl;
    }else{
        std::cout<<head_ptr->key;
        while(head_ptr->next != nullptr){
            head_ptr = head_ptr->next;
            std::cout<<" "<<head_ptr->key;
        }
        std::cout<<std::endl;
    }
}

Node* find(Node* head_ref, int key){
    if (head_ref == nullptr){
        return nullptr;
    }else{
        if (head_ref->key == key){
            return head_ref;
        }
        while(head_ref->next != nullptr){
            head_ref = head_ref->next;
            if (head_ref->key == key){
                return head_ref;
            }
        }
        return nullptr;
    }
}

void remove_key(Node*& head_ptr, int key){
    Node* pointer = head_ptr;
    if (head_ptr != nullptr){
        if(head_ptr->key == key){
            head_ptr = head_ptr->next;
            delete pointer;
        }else{
            while(pointer->next != nullptr){
                Node* pointer_next = pointer->next;
                if(pointer_next->key == key){
                    pointer->next = pointer_next->next;
                    delete pointer_next;
                    break;
                }else{
                    pointer = pointer_next;
                }
            }
        }
    }
}

int main() {
    Node* HEAD = nullptr;
    push_back(HEAD, 0);
    push_back(HEAD, 1);
    push_back(HEAD, 2);
    push_back(HEAD, 3);
    remove_key(HEAD, 6);
    remove_key(HEAD, 0);
    print_list(HEAD);
  }