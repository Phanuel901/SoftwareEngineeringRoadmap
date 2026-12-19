/*

A. i) true - both the left and right sides are true since 10 is both greater than 5 and less than 20.
   ii) true - even though the first side is false, c++ moves to the second part and evaluates it as true, hence the whole condition is true.
   iii) true - a is true and b is false so the AND generally evaluates it ti false then the NOT gives it's opposite which is true.
   iv) Valid - the program's logic is incorrect since the condition requires the value to be both less than 0 and more than 255, and 300 does not fit both those conditions.
   v) it prints Access denied - in the inner bracket, the user is not logged in but is an admin, that makes that part of the condition to be true. Then true && false, it evaluates to false hence the access is denied.

 */

 // B
 #include<iostream>
 #include<string>
 using namespace std;

 int main() {
    int age;
    bool isValid = true;

    cout << "Enter your age: " << endl;
    cin >> age;

    if (age < 0 || age > 120) {
        cout << "Invalid age!" << endl;
    } else{
        if (age >= 18 && isValid) {
            cout << "Eligible " << endl;
        } else {
            cout << "Not Eligible " << endl;
        }
    }
    return 0;
 }