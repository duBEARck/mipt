#include <iostream>

struct Point{
    double x;
    double y;
    double z;
};

Point make_point(double x, double y, double z){ //добавлять указатель* или ссылку& нет смысла, так как данные сдохнут вместе с функцией
    return Point{.x = x, .y = y, .z = z};
}

void process(Point p, Point& p2, Point* p3){ //первое создаёт копирование (нет смысла), второе и третье - ок.

}

int main(){
    Point p1{1,2,3};
    Point p2{.x=1, .y=2, .z=3}; //нельзя менять порядок, можно пропускать
    std::cout << p1.x << " " << p1.y << " " << p1.z << std::endl; 
    Point* points = new Point[100]; //массив point-ов
    for (int i=0; i<100; i++){
        points[i].x = i;
        points[i].y = 2*i;
        points[i].z = 3*i;
    }
    std::cout << (points+37)->x << std::endl;  // <=> points[37].x
}