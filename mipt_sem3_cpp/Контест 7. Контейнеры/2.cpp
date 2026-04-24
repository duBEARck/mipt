// Есть лес с неизвестным количеством кроликов. Мы опросили n кроликов: «Сколько кроликов такого же цвета, как вы?» 
//и собрали ответы в целочисленный массив ответов, где answers[i] — это ответ i-го кролика. 
//Считается, что все кролики знают друг друга и говорят всегда правду.
// Учитывая массив ответов, вычислите минимальное количество кроликов, которое может быть в лесу.

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

int numRabbits(std::vector<int>& answers) {
    std::unordered_map<int, int> freq;
    for (int num : answers){
        ++freq[num];
    }
    std::vector<std::pair<int, int>> elements;
    for (auto& [num, count]: freq){
        elements.push_back(std::pair<int, int>(num, count));
    }
    int all = 0;
    for (std::pair<int, int>element : elements){
        if (element.first == 0){
            all += element.second;
        }else{
            if (element.second < element.first +1){
                all += element.first +1;
            }else{
                all += (element.first +1) * (element.second / (element.first +1));
                if (element.second % (element.first +1) != 0){
                    all += (element.first +1);
                }
            }
        }
    }
    return all;
}

int main(){
    std::vector<int> B = {10,10,10};
    std::cout<<numRabbits(B)<<std::endl;
}