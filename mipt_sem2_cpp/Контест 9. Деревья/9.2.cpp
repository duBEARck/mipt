struct Node {
    int key;
    Node* left;
    Node* right;
    Node* parent;
};

void insert_node(Node*& tree, int new_key) {
    if (tree == nullptr) {
        tree = new Node(new_key);
        return;
    }
    
    Node* current = tree;
    Node* parent = nullptr;
    bool is_right = false;
    
    while (current != nullptr) {
        parent = current;
        if (new_key > current->key) {
            current = current->right;
            is_right = true;
        } else {
            current = current->left;
            is_right = false;
        }
    }
    
    if (is_right) {
        parent->right = new Node(new_key);
    } else {
        parent->left = new Node(new_key);
    }
}