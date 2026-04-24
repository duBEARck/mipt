template <typename element_t>
struct BranchList {
    element_t const element;
    BranchList<element_t> *next;
    BranchList<element_t> *branch;
};


#include<iostream>
template <typename element_t>
void print_branch_list(BranchList<element_t> const *head, unsigned level) {
    if (nullptr == head) return;
    for (unsigned cnt = 0; cnt != level; ++cnt)
        std::cout << '-';
    std::cout << head->element << '\n';
    print_branch_list(head->branch, level + 1u);
    print_branch_list(head->next, level);
}

template <typename element_t>
void delete_branch_list(BranchList<element_t> *head) {
    if (nullptr == head) return;
    if (nullptr != head->branch)
        delete_branch_list(head->branch);
    auto tmp = head->next;
    delete head;
    delete_branch_list(tmp);
}

#include <memory>
template <typename element_t>
BranchList<element_t>* copy(BranchList<element_t>* const head){
    if(head == nullptr){
        return nullptr;
    }else{
        auto deleter = [](BranchList<element_t>* list){delete_branch_list(list);};

        std::unique_ptr<BranchList<element_t>, decltype(deleter)> new_next(copy(head->next), deleter);
        std::unique_ptr<BranchList<element_t>, decltype(deleter)> new_branch(copy(head->branch), deleter);
        

        BranchList<element_t>* new_list = new BranchList<element_t>{head->element, new_next.get(), new_branch.get()};
        new_next.release();
        new_branch.release();

        return new_list;
    }
}



#include<memory>
int main() {
    using BLI = BranchList<int>;
    auto bl = new BLI{1, new BLI{2, new BLI{3, nullptr, new BLI{31, nullptr, nullptr}}, new BLI{21, new BLI{22, nullptr, nullptr}, new BLI{211, nullptr, nullptr}}}, nullptr};

    try {
        auto bl_copy = copy(bl);
        print_branch_list(bl_copy, 0u);
        delete_branch_list(bl_copy);
    } catch(...) {
        std::cerr << "Error" << std::endl;
    }

    delete_branch_list(bl);

    return 0;
}