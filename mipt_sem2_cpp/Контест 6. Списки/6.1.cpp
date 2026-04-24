#include <iostream>

bool skobki(){
    int count = 0;
    char c;
    
    while ((c = std::getchar()) != '\n' and c != '\0') {
        if (c == '(') {
            count++;
        } else if (c == ')') {
            count--;
            if (count < 0) return false;
        }
    }
    if (count == 0){
        return true;
    }else{
        return false;
    }
}

int main() {
	if (skobki()){
		std::cout<<"YES"<<std::endl;
	}else{
        std::cout<<"NO"<<std::endl;
    }
}