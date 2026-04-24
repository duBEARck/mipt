#include <iostream>

struct Node{
    char key;
    Node* next = nullptr;
};

int main(){
    bool unaru =true;
    Node* stek = new Node{'e', nullptr};
    Node* ptr = new Node{'s', nullptr};
    char c;
    Node* current = ptr;
    while ((c = std::getchar()) != '\n' and c != '\0') {
        if (c=='0' or c=='1' or c=='2' or c=='3' or c=='4' or c=='5' or c=='6' or c=='7' or c=='8' or c=='9'){
            Node* new_node = new Node{c, nullptr};
            current->next = new_node;
            current = current->next;
            unaru = false;
        }else{
            if (c == '('){
                Node* new_node = new Node{c, stek};
                stek = new_node;
                unaru = true;
            }else{
                if (c == ')'){
                    char b = stek->key;
                    while (b != '(' and b != 'e'){
                        Node* new_node = new Node{b, nullptr};
                        current->next = new_node;
                        current = current->next;
                        Node* deletion = stek;
                        stek = stek->next;
                        delete deletion;
                        b = stek->key;
                    }
                    Node* deletion = stek;
                    stek = stek->next;
                    delete deletion;
                    b = stek->key;
                    unaru = false;
                }else{
                    if (c == '-' and unaru == true){
                        Node* new_node = new Node{'~', stek};
                        stek = new_node;
                        unaru = true;
                    }else{
                        if (c == '+' or c =='-'){
                            if (stek->key =='+' or stek->key =='-' or stek->key =='*' or stek->key =='/' or stek->key =='~'){
                                Node* new_node = new Node{stek->key, nullptr};
                                current->next = new_node;
                                current = current->next;
                                stek->key = c;
                            }else{
                                Node* new_node = new Node{c, stek};
                                stek = new_node;
                            }
                            unaru = true;
                        }else{
                            if (stek->key =='*' or stek->key =='/' or stek->key =='~'){
                                Node* new_node = new Node{stek->key, nullptr};
                                current->next = new_node;
                                current = current->next;
                                stek->key = c;
                            }else{
                                Node* new_node = new Node{c, stek};
                                stek = new_node;
                            }
                            unaru = true;
                        }
                    }
                }
            }
        }
    }
    while (stek->key != 'e'){
        Node* new_node = new Node{stek->key, nullptr};
        current->next = new_node;
        current = current->next;
        stek = stek->next;
    }
    delete stek;
    if (ptr->next != nullptr){
        current = ptr;
        ptr = ptr->next;
        delete current;
        while (ptr->next != nullptr){
            current = ptr;
            std::cout<<ptr->key<< " ";
            ptr = ptr->next;
            delete current;
        }
        std::cout<<ptr->key<<std::endl;
        delete ptr;
    }else{
        delete ptr;
    }
    
}