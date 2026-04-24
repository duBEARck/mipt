template<typename state_t>
struct ListPair final {
    state_t const state;
    ListPair<state_t> *next_state;
};
template <typename state_t>
ListPair<state_t>* push_list(ListPair<state_t> *tail, state_t const &state) {
    return new ListPair<state_t>{state, tail};
}
template <typename state_t>
void delete_list(ListPair<state_t> *head) {
    while (head) {
        auto next = head->next_state;
        delete head;
        head = next;
    }
}
template <typename state_t>
ListPair<state_t>* reverse_list(ListPair<state_t> *head) {
    ListPair<state_t>* prev = nullptr;
    while (head) {
        ListPair<state_t>* next = head->next_state;
        head->next_state = prev;
        prev = head;
        head = next;
    }
    return prev;
}



template <typename state_t, typename... Args>
ListPair<state_t>* make_list_from_arguments(Args... states) {
    ListPair<state_t>* head = nullptr;
    
    auto add_to_front = [&head](state_t state) {
        head = push_list(head, state);
    };
    
    (add_to_front(states), ...);
    
    return reverse_list(head);
}

