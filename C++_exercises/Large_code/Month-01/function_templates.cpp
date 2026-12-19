#include <iostream>
using namespace std;

template <typename T>
T add(T a, T b) {
    return a + b;
}

template <typename T>
T subtract(T a, T b) {
    return a - b;
}

template <typename T>
T multiply(T a, T b) {
    return a * b;
}

template <typename T>
T divide(T a, T b) {

    if (b == 0) {
        cout << "Error: Division by zero!" << endl;
        return T{};
    }

    return a / b;
}

int main() {

    cout << add(10, 5) << endl;
    cout << subtract(10.5, 5.5) << endl;
    cout << multiply(4, 5) << endl;
    cout << divide(20.0, 4.0) << endl;

    return 0;
}


/*
return T{};

This value-initializes an object of type T. For numeric types such as int and double, it produces zero.
*/