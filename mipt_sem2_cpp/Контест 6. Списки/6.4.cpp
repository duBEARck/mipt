#include <iostream>

struct Node {
    int value;
    Node* next;
};

int find_middle(const Node* head){
    const Node* slow = head;
    const Node* fast = head;
    while (fast->value != 0){
        slow = slow->next;
        fast = fast->next;
    	if (fast->value != 0) {
            fast = fast->next;
        }
    }
    return slow->value;
}
