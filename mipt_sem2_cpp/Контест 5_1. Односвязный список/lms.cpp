#include <iostream>

//второе задание;
unsigned notpowerof2(unsigned number){
    unsigned the = 1;
    while (the*2<number){
        the *= 2;
    }
    return the;
}
char next(char a){
    if (a!= 'z' and a!= 'Z'){
        return a+1;
    }else{
        if (a == 'z'){
            return 'a';
        }else{
            return 'A';
        }
    }
}
void generate(char string[], unsigned size){
    if (size != 1){
        unsigned bin = notpowerof2(size);
        generate(string, bin);
        unsigned counter = bin;
        while (counter != size){
            string[counter] = next(string[counter-bin]); 
            ++counter;
        }
    }
}
void printArray(char* arr, unsigned N){
    for (int i=0; i<N-1; ++i){
        std::cout<<arr[i]<<" ";
    }
    std::cout<<arr[N-1] <<std::endl;
}

//третье задание;
bool proverka(char const string[], unsigned pattern, unsigned size){
    if (size%pattern != 0){
        return false;
    }
    unsigned count = 0;
    while (count != pattern){
        for (unsigned i=0; i< size/pattern; ++i){
            if (string[count] != string[count+i*pattern]){
                return false;
            }
        }
        ++count;
    }
    return true;
}
unsigned shortest_repeat_prefix(char const string[]){
    unsigned size =0;
    while (string[size] != 0){
        ++size;
    }
    unsigned min = size;
    for (unsigned i=1; i<=size/2; ++i){
        if (proverka(string, i, size)==true){
            min = i;
            break;
        }
    }
    return min;
}

//четвёртое задание
int recursion_4(int const *points, unsigned begin_idx, unsigned end_idx, int& A, int&B, bool who){
    if (end_idx != begin_idx){
        if (who == true){
            if ( (points[begin_idx]-points[begin_idx+1]) > (points[end_idx]-points[end_idx-1])){
                A += points[begin_idx];
                recursion_4(points, begin_idx+1, end_idx, A, B, false);
            }else{
                A += points[end_idx];
                recursion_4(points, begin_idx, end_idx-1, A, B, false);
            }
        }else{
            if ( (points[begin_idx]-points[begin_idx+1]) > (points[end_idx]-points[end_idx-1])){
                B += points[begin_idx];
                recursion_4(points, begin_idx+1, end_idx, A, B, true);
            }else{
                B += points[end_idx];
                recursion_4(points, begin_idx, end_idx-1, A, B, true);
            }
        }
    }
    return points[begin_idx];
}
bool predict_the_winner(int const *points, unsigned size){
    int A=0; int B = 0;
    int last = recursion_4(points,0,size-1,A,B, true);
    if (size%2 == 0){
        B += last;
    }else{
        A += last;
    }
    if (A>=B){
        return true;
    }else{
        return false;
    }
}

//пятое задание
unsigned recursion_5(unsigned *arr, unsigned size, bool way){
    unsigned* arr_new = new unsigned[size/2];
    unsigned counter = 0;
    if (size == 1){
        delete[] arr_new;
        return arr[0];
    }
    unsigned result;
    if (way == true){
        while (counter*2 < size-1){
            arr_new[counter] = arr[1+counter*2];
            ++counter;
        }
        result = recursion_5(arr_new, size/2, false);
        delete[] arr_new;
    }else{
        while (counter*2 < size-1){
            arr_new[size/2 -1 -counter] = arr[size-2-counter*2];
            ++counter;
        }
        result = recursion_5(arr_new, size/2, true);
        delete[] arr_new;
    }
    return result;
}
unsigned last_number(unsigned max){
    unsigned arr[max];
    for (unsigned i=1; i<=max; ++i){
        arr[i-1] = i;
    }
    return recursion_5(arr, max, true);
}

int main(){
    std::cout<<last_number(22)<<std::endl;
    return 0;
}