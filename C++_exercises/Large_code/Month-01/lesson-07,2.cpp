//exercise
#include<iostream>
using namespace std;

double calculateTotal(double price, int quantity = 1, double discount = 0);

double calculateTotal(double price, int quantity, double discount) {
    double total = price * quantity;
    total -= total * (discount/100);
    cout << "Total: " << total << endl;
    return total;
}

int main() {
    calculateTotal(500);
    calculateTotal(500, 3);
    calculateTotal(500, 3, 10);
    return 0;
}