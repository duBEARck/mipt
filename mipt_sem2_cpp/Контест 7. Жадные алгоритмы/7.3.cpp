#include <iostream>

struct Node{
    unsigned key = 0;
    Node* next = nullptr;
};

unsigned check(unsigned number, Node* money){
    unsigned count = 0;
    while (number != 0){
        if (number / money->key > 0){
            ++count;
            number -= money->key;
        }else{
            Node* deletion = money;
            money = money->next;
            delete deletion;
        }
    }
    delete money;
    return count;
}



int main(){
    unsigned k;
    std::cin>>k;
    unsigned a;
    std::cin>>a;
    Node* ptr = new Node{a,nullptr};
    for(unsigned i=0; i<k-1; ++i){
        std::cin>>a;
        Node* new_ptr = new Node{a,ptr};
        ptr = new_ptr;
    }
    std::cin>>a;
    std::cout<<check(a, ptr)<<std::endl;
    return 0;
}