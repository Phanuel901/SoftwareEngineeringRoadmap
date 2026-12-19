/*Modify your C++ program to accept an integer from the user and display its decimal, 8-bit binary and hexadecimal representations. 
Validate that the input is between 0 and 255.
*/
#include<iostream>
#include<bitset>
using namespace std;

int main() {
     int number;

    cout << "Enter number: " << endl;
    cin >> number;

    if (number < 0 || number > 255) 
    {
        cout << "Invalid number!!!" << endl;
        
    } else {
        cout << "Decimal: " << number << endl;
        cout << "Binary: " << bitset<8>(number) << endl;
        cout << "Hexadecimal: " << hex << uppercase << number <<endl;
        
    }
    return 0;
}