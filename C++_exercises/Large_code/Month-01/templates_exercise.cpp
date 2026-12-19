#include <iostream>
using namespace std;

template <typename T>
T maximum(T a, T b) {
    if (a > b) {
        return a;
    }
    else {
        return b;
    }
}

int main() {

    int num1, num2;
    double num3, num4;
    float num5, num6;

    cout << "Enter two integers: ";
    cin >> num1 >> num2;

    cout << "Enter two doubles: ";
    cin >> num3 >> num4;

    cout << "Enter two floats: ";
    cin >> num5 >> num6;

    cout << "\nThe larger integer is: "
         << maximum(num1, num2) << endl;

    cout << "The larger double is: "
         << maximum(num3, num4) << endl;

    cout << "The larger float is: "
         << maximum(num5, num6) << endl;

    return 0;
}