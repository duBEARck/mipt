#include <iostream>

struct Time{
    unsigned h;
    unsigned m;
    unsigned s;
};

Time sum(Time t1, Time t2){
    return Time{.h =(t1.h + t2.h + (t1.m + t2.m + (t1.s + t2.s)/60)/60 )%24, .m = (t1.m + t2.m + (t1.s + t2.s)/60)%60, .s = (t1.s + t2.s)%60};
}



int main(){
    Time t1;
    Time t2;
    std::cin>>t1.h>>t1.m>>t1.s>>t2.h>>t2.m>>t2.s;
    Time t3 = sum(t1,t2);
    if (t3.h /10 == 0){
        std::cout<<0;
    }
    std::cout<<t3.h<<":";
    if (t3.m /10 == 0){
        std::cout<<0;
    }
    std::cout<<t3.m<<":";
    if (t3.s /10 == 0){
        std::cout<<0;
    }
    std::cout<<t3.s<<std::endl;
}
