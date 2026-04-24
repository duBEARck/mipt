#include <iostream>

struct Node{
    int key=0;
    Node*left=nullptr;
    Node*right=nullptr;
    Node*parent=nullptr;
};

void insert_node(Node*& tree, int new_key){
    if (tree == nullptr){
        tree =  new Node{new_key};
    }else{
        bool is_right=(new_key>tree->key);
        Node* current = tree;
        Node* prev = tree;
        while (current != nullptr){
            prev = current;
            if (current->key < new_key){
                current = current->right;
                is_right = true;
            }else{
                current = current->left;
                is_right = false;
            }
        }
        Node* ptr =  new Node{new_key,nullptr, nullptr, prev};
        if (is_right){
            prev->right = ptr;
        }else{
            prev->left = ptr;
        }
    }
}

Node* min(Node*& tree){
    if (tree == nullptr){
        return tree;
    }
    Node* prev = tree;
    Node* current = tree;
    while (current != nullptr){
        prev = current;
        current = current->left;
    }
    return prev;
}

Node* max(Node*& tree){
    if (tree == nullptr){
        return tree;
    }
    Node* prev = tree;
    Node* current = tree;
    while (current != nullptr){
        prev = current;
        current = current->right;
    }
    return prev;
}

Node* find(Node*& tree, int key){
    if (tree == nullptr){
        return tree;
    }
    Node* current = tree;
    while (current != nullptr){
        if (current->key < key){
            current = current->right;
        } else if (current->key > key){
            current = current->left;
        }else{
            return current;
        }
    }
    return nullptr;
}

Node* next(Node*& tree, int key){
    Node* current = find(tree, key);
    if(current == nullptr){
        return nullptr;
    }
    if (current->right == nullptr){
        if (current->parent != nullptr and current == current->parent->left){
            return current->parent;
        }else{
            return nullptr;
        }
    }
    Node* next = current->right;
    if (next->left == nullptr){
        return next;
    }else{
        Node*prev = next;
        while (next != nullptr){
            prev = next;
            next = next->left;
        }
        return prev;
    }
}

void print_inorder(Node* node) {
    if (node == nullptr){
        return;
    }else{
        print_inorder(node->left);
        std::cout << node->key << " ";
        print_inorder(node->right);
    }
}

void print_preorder(Node* node) {
    if (node == nullptr){
        return;
    }else{
        std::cout << node->key << " ";
        print_preorder(node->left);
        print_preorder(node->right);
    }
}

void print_postorder(Node* node) {
    if (node == nullptr){
        return;
    }else{
        print_postorder(node->left);
        print_postorder(node->right);
        std::cout << node->key << " ";
    }
}

enum TraverseType { INORDER, PREORDER, POSTORDER };

void print(Node*& tree, const TraverseType type) {
    if (tree != nullptr) {
        switch (type) {
            case INORDER:
                print_inorder(tree);
                break;
            case PREORDER:
                print_preorder(tree);
                break;
            case POSTORDER:
                print_postorder(tree);
                break;
        }
    }
    std::cout << std::endl;
}

using std::cout;
using std::endl;

int main() {
    Node* tree = nullptr;
    insert_node(tree, 4);
    insert_node(tree, 2);
    insert_node(tree, 3);
    insert_node(tree, 1);
    insert_node(tree, 6);
    insert_node(tree, 5);
    insert_node(tree, 7);
    print(tree, TraverseType::INORDER);    // 1 2 3 4 5 6 7
    print(tree, TraverseType::PREORDER);   // 4 2 1 3 6 5 7
    print(tree, TraverseType::POSTORDER);  // 1 3 2 5 7 6 4
    delete tree->left->left;
    delete tree->left->right;
    delete tree->left;
    delete tree->right->left;
    delete tree->right->right;
    delete tree->right;
    delete tree;
    return 0;
  }