#include <iostream>

struct Node{
    unsigned count = 0;
    char type = ' ';
    Node* next = nullptr;
};

char reverse(char c){
    if (c == '('){
        return ')';
    }
    if (c == '<'){
        return '>';
    }
    if (c == '['){
        return ']';
    }
    if (c == '{'){
        return '}';
    }
    return c;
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

bool skobki(){
    Node* ptr = new Node;
    Node* current_ptr = ptr;
    Node* dogonyala = ptr;
    char c;
    while ((c = std::getchar()) != '\n' and c != '\0') {
        if (reverse(c) != c){
            if (current_ptr->type != ' '){
                Node* new_ptr = new Node;
                current_ptr->next = new_ptr;
                current_ptr = new_ptr;
            }
            current_ptr->type = reverse(c);
            current_ptr->count += 1;
        }else{
            if (current_ptr->type == c){
                if (current_ptr->count >0){
                    current_ptr->count -= 1;
                    if (current_ptr->count == 0){
                        current_ptr->type = ' ';
                        if (current_ptr != ptr){
                            while(dogonyala->next != current_ptr){
                                dogonyala = dogonyala->next;
                            }
                            delete current_ptr;
                            current_ptr = dogonyala;
                            dogonyala = ptr;
                        }
                    }
                }else{
                    destroy_list(ptr);
                    return false;
                }
            }else{
                destroy_list(ptr);
                return false;
            }
        }
    }
    if (ptr->count != 0){
        destroy_list(ptr);    
        return false;
    }
    destroy_list(ptr);
    return true;
}

int main() {
    if (skobki()){
		std::cout<<"YES"<<std::endl;
	}else{
        std::cout<<"NO"<<std::endl;
    }
}