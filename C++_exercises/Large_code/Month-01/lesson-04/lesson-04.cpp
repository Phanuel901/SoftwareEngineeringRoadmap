#include <iostream>
#include <string>
using namespace std;

double add(double a, double b) {
    double result = a + b;
    cout << "sum: " << result << endl;
    return a + b;
    
}

double subtract(double a, double b) {
    double result = a - b;
    cout << "Subtraction: " << result << endl;
    return a - b;
}

double multiply(double a, double b) {
    double result = a * b;
    cout << "Multiplication: " << result << endl;
    return a * b;
}

double divide(double a, double b) {
    

    if (b == 0) {
        cout << "Error: Denoinator should be a non-zero value!" << endl;
        return 0.0;
    } 

    double result = a / b;

    cout << "Quotient: " << result << endl;

    return a / b;
}

int main() {
    double a, b;

    cout << "---- Simple Calculator ----" << endl;
    cout << "Enter first number: " << endl;
    cin >> a;
    cout << "Enter second number: " << endl;
    cin >> b;

    double summ = add(a, b);
    double difference = subtract(a, b);
    double product = multiply(a, b);
    double quotient = divide(a, b);

    return 0;
}