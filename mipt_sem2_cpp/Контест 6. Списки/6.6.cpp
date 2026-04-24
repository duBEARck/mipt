#include <iostream>
#include <string>

struct Node{
    int key;
    Node* next = nullptr;
};

int main() {
    std::string input;
    std::getline(std::cin, input);
    input += ' ';
    
    std::string task="";
    std::string counter="";
    Node* temporary = nullptr;

    std::string current_token;

    for (char c : input) {
        if (c == ' ') {
            if (!current_token.empty()){
                if (current_token == "stop"){
                    break;
                }
                if (current_token == "*"){
                    task.insert(0, "*");
                    counter.insert(0, "2");
                    Node* new_temporary = new Node {0, temporary};
                    temporary = new_temporary;
                }else if (current_token == "+"){
                    task.insert(0, "+");
                    counter.insert(0, "2");
                    Node* new_temporary = new Node {0, temporary};
                    temporary = new_temporary;
                }else{
                    if (counter[0] != '1'){
                        temporary->key = std::stoi(current_token);
                        counter[0] = '1';
                    }else{
                        if (task[0] == '*'){
                            temporary->key *= std::stoi(current_token);
                            task.erase(0, 1);
                            counter.erase(0,1);
                        }else{
                            temporary->key += std::stoi(current_token);
                            task.erase(0, 1);
                            counter.erase(0,1);
                        }
                        if (temporary->next != nullptr){
                            if (counter[0] != '1'){
                                counter[0] = '1';
                                temporary->next->key = temporary->key;
                            }else{
                                if (task[0] == '*'){
                                    temporary->next->key *= temporary->key;
                                }
                                if (task[0] == '+'){
                                    temporary->next->key += temporary->key;
                                }
                                if (counter[0] == '1'){
                                    task.erase(0, 1);
                                    counter.erase(0,1);
                                    counter[0] = '1';
                                }
                            }
                            Node* next_temp = temporary->next;
                            delete temporary;
                            temporary = next_temp;
                        }
                    }
                }
            }
            current_token.clear();
        } else {
            current_token += c;
        }
    }
    std::cout<<temporary->key<<std::endl;
    while (temporary != nullptr) {
        Node* to_delete = temporary;
        temporary = temporary->next;
        delete to_delete;
    }
}