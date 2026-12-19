#include<iostream>
using namespace std;

int main() {
    auto square = [] (int a) {
        return a * a;
    };

    cout << "The square of the number is: " << square(7) << endl;
    return 0;
}