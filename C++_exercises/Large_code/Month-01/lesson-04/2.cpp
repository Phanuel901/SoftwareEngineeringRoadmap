#include <iostream>
using namespace std;

// Area of a rectangle
double area(double length, double width) {
    return length * width;
}

// Area of a square
double area(double side) {
    return side * side;
}

// Area of a triangle
double area(double base, double height, int shape) {
    return 0.5 * base * height;
}

// Area of a circle
double area(double radius, double pi) {
    return pi * radius * radius;
}

int main() {

    cout << "Area of a rectangle: " << area(7, 20) << endl;

    cout << "Area of a square: " << area(6) << endl;

    cout << "Area of a triangle: " << area(45, 70, 1) << endl;

    cout << "Area of a circle: " << area(7, 3.142) << endl;

    return 0;
}