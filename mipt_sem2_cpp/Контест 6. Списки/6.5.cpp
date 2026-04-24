#include <iostream>

struct Node{
    int key;
    Node* next = nullptr;
};

Node* read_list(Node*& head){
    int element;
    std::cin>>element;
    bool flag = false;
    if (head == nullptr){
        Node* first_node = new Node();
        *first_node = {element, nullptr};
        head = first_node;
        if (element != 0){
            std::cin>>element;
        }else{
            flag = true;
        }
    }
    Node* ptr = head;
    if (element != 0){
        while (element != 0){
            Node* new_node = new Node();
            *new_node = {element, nullptr};
            ptr->next = new_node;
            ptr = new_node;
            std::cin>>element;
        }
    }
    if (flag == false){
        Node* last_node = new Node();
        *last_node = {0, nullptr};
        ptr->next = last_node;
    }
    return head;
}

Node* reverse(Node* head){
    Node* ptr = head;
    Node* next = head;
    if (head -> key != 0){
        next = head->next;
    }
    head->next = nullptr;
    while (next->key != 0){
        head = next;
        next = next->next;
        head->next = ptr;
        ptr = head;
    }
    next->next = head;
    return next;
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

int main(){
    Node* ptr = nullptr;
    read_list(ptr);
    ptr = reverse(ptr);
    print_list(ptr);
    destroy_list(ptr);
}