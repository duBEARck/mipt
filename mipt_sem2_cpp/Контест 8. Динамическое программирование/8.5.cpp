#include <iostream>
#include <string>

void minbothlenght(std::string s1, std::string s2, unsigned** arr, unsigned n, unsigned m){
    if (s1[n-1] == s2[m-1]){
        if ( arr[n-1][m-1] == 0 and n != 1 and m != 1){
            minbothlenght(s1, s2, arr, n-1, m-1);
        }
        arr[n][m] = arr[n-1][m-1]+1;
    }else{
        if ( arr[n-1][m] == 0 and n != 1){
            minbothlenght(s1, s2, arr, n-1, m);
        }
        if ( arr[n][m-1] == 0 and m != 1){
            minbothlenght(s1, s2, arr, n, m-1);
        }
        arr[n][m] = std::max(arr[n][m-1], arr[n-1][m]);
    }
}

int main(){
    std::string s1;
    std::string s2;
    std::cin>>s1>>s2;
    unsigned n = s1.length();
    unsigned m = s2.length();
    unsigned** arr = new unsigned*[n+1];
    for(unsigned i = 0; i <= n; ++i) {
        arr[i] = new unsigned[m+1]();
    }
    minbothlenght(s1, s2, arr, n, m);
    unsigned l = std::min(n, m);
    std::cout<<(arr[n][m]*100/l)<<std::endl;
    for (unsigned i = 0; i <= n; ++i) {
        delete[] arr[i];
    }
    delete[] arr;
}
