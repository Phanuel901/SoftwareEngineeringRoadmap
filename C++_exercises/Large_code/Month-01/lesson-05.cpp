#include<iostream>
using namespace std;

int increaseByValue(int number) {
    return number + 10;
}

int increaseByReference(int &number) {
    number += 10;
    return number;
}

int main () {
    int num = 20;
    increaseByValue(num);
    cout << "After increaseByValue: " << num << endl;

    increaseByReference(num);
    cout << "After increaseByReference: " << num << endl;
}