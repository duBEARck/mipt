#include <iostream>

struct Line{
    double x1;
    double y1;
    double x2;
    double y2;
};

bool proverka(Line l1, Line l2){
    float A1 = (l1.y2 - l1.y1)/(l1.x2 - l1.x1);
    float A2 = (l2.y2 - l2.y1)/(l2.x2 - l2.x1);

    float B1 = l1.y1 - l1.x1*A1;
    float B2 = l2.y1 - l2.x1*A2;

    float Delta = -A2 + A1;
    if ( (l1.x2==l2.x1 and l1.y2 == l2.y1) or (l1.x1 == l2.x2 and l1.y1 == l2.y2)){
            return true;
    }else{
        if ((l1.x1 - l1.x2) != 0 and (l2.x1 - l2.x2)!= 0 and Delta != 0){
            float x = (B1-B2)/(A2-A1);
            if ( ((x<=l1.x2 and x>=l1.x1) and (x<=l2.x2 and x>=l2.x1)) or ((x<=l1.x2 and x>=l1.x1) and (x>=l2.x2 and x<=l2.x1))
                    or
                 ((x>=l1.x2 and x<=l1.x1) and (x<=l2.x2 and x>=l2.x1)) or ((x>=l1.x2 and x<=l1.x1) and (x>=l2.x2 and x<=l2.x1)) ){
                return true;
            }else{
                return false;
            }
        }else{
            if (l1.x1 == l1.x2 and l2.x1 != l2.x2){
                float y = A2*l2.x1 + B2;
                if ( (y<=l1.y2 and y>=l1.y1) or (y>=l1.y2 and y<=l1.y1) ){
                    return true;
                }else{
                    return false;
                }
            }
            if (l2.x1 == l2.x2 and l1.x1 != l1.x2){
                float y = A1*l1.x1 + B1;
                if ( (y<=l2.y2 and y>=l2.y1) or (y>=l2.y2 and y<=l2.y1) ){
                    return true;
                }else{
                    return false;
                }
            }
            return false;
        }
    }
    
}

int main(){
    Line l1; Line l2;
    std::cin>>l1.x1>>l1.y1>>l1.x2>>l1.y2>>l2.x1>>l2.y1>>l2.x2>>l2.y2;
    //Line l3 = {.x1 = l1.y1, .y1 = l1.x1, .x2 = l1.y2, .y2 = l1.x2};
    //Line l4 = {.x1 = l2.y1, .y1 = l2.x1, .x2 = l2.y2, .y2 = l2.x2};
    if (proverka(l1, l2) == true){ //or proverka(l2, l4)
        std::cout<<"YES"<<std::endl;
    }else{
        std::cout<<"NO"<<std::endl;
    }
}