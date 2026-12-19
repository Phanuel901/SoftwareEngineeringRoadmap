#include<iostream>
using namespace std;


int main() {
    int balance = 1000;

    auto deposit = [&balance] ( int amount) {
        balance += amount;

        cout << "Updated Balance: " << balance << endl;
    };

    deposit(500);
}