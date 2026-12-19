#include<iostream>
using namespace std;

//area of rectangle
double area(double length, double width) {
    return length * width;
}

//area of square
double area(double side1) {
    return side1 * side1;
}

//area of a triangle
double area(double base, double height, int dummy) {
    return 0.5 * base * height;
}

//area of a circle
double area(int radius, double pi) {
    return pi * radius * radius;
}

int main () {
    //calculating area of different shapes by function overloading.

    cout << "Area of a rectangle: " << area(7, 20) << endl;

    cout << "Area of a square: " << area(6, 0) << endl;

    cout << "Area of a triangle: " << area(45, 70, 0) << endl;

    cout << "Area of a circle: " << area(7, 3.142) << endl;
    return 0;
}   