//default parameters and function declration
#include<iostream>
using namespace std;

//function declaration
void greet(string name = "Phanuel");

//function definition
void greet(string name) {
    cout << "Hola " << name << " Como estas?" << endl;
}

int main() {
    greet("Zaina");
    greet();
    return 0;
}