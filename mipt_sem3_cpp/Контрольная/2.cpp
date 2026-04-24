#include<memory>
template <typename element_t>
struct BranchList {
    element_t const element;
    std::unique_ptr<BranchList<element_t>> next;
    std::unique_ptr<BranchList<element_t>> branch;

    BranchList(element_t const &element): BranchList(element, nullptr, nullptr) { }
    BranchList(element_t const &element, std::unique_ptr<BranchList<element_t>> next, std::unique_ptr<BranchList<element_t>> branch): 
        element(element), next(std::move(next)), branch(std::move(branch)) { }
};


template <typename element_t> 
std::unique_ptr<BranchList<element_t>> flat(std::unique_ptr<BranchList<element_t>> head){
    if(head == nullptr){
        return nullptr;
    }else{
        std::unique_ptr<BranchList<element_t>> flat_branch = flat(std::move(head->branch));
        std::unique_ptr<BranchList<element_t>> flat_next = flat(std::move(head->next));

        head->branch = nullptr;

        if (flat_branch == nullptr){
            head->next = std::move(flat_next); 
        }else{
            head->next = std::move(flat_branch);
            BranchList<element_t>* tail = (head->next).get();
            while(tail->next != nullptr){
                tail = (tail->next).get();
            }
            tail->next = std::move(flat_next);
        }
        return head;
    }
}


#include <iostream>

template <typename element_t>
void print_branch_list(std::unique_ptr<BranchList<element_t>> &head, unsigned level) {
    if (!head) return;
    for (unsigned cnt = 0; cnt != level; ++cnt)
        std::cout << '-';
    std::cout << head->element << '\n';
    print_branch_list(head->branch, level + 1u);
    print_branch_list(head->next, level);
}

int main() {
    using BLI = BranchList<int>;
    auto initial = std::make_unique<BLI>(1, 
        std::make_unique<BLI>(2, 
             std::make_unique<BLI>(3, nullptr, std::make_unique<BLI>(31, nullptr, nullptr)), 
                 std::make_unique<BLI>(21, std::make_unique<BLI>(22, nullptr, nullptr), 
                      std::make_unique<BLI>(211, nullptr, nullptr))), nullptr);

    std::cout << "ORIGINAL" << std::endl;
    print_branch_list(initial, 0u);

    std::cout << '\n';
    std::cout << "FLAT" << std::endl;
    auto flt = flat(std::move(initial));
    print_branch_list(flt, 0u);
    return 0;
}