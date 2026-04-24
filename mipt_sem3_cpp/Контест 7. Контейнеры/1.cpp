// На вход подается массив целых чисел размера n и число k.
// Верните k самых часто встречающихся элементов.

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

std::vector<int> majorityKElements(const std::vector<int>& nums, const int k) {
    std::unordered_map<int, int> freq;
    for (int num : nums){
        ++freq[num];
    }
    std::vector<std::pair<int, int>> elements;
    for (auto& [num, count]: freq){
        elements.push_back(std::pair<int, int>(num, count));
    }
    std::sort(elements.begin(), elements.end(),[](const std::pair<int, int> a, const std::pair<int, int> b){return a.second > b.second;});

    std::vector<int> result;
    for (int i = 0; i< elements.size() && i<k; ++i){
        result.push_back(elements[i].first);
    }
    return result;
}

int main(){
    std::vector<int> B = {1,2,2,2,2,2,3,4,5,5,5,6,7};
    std::vector<int> A = majorityKElements(B, 3);
    for (int num: A){
        std::cout<<num<< " ";
    }
    std::cout<<std::endl;
}
