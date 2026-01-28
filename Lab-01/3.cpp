#include <iostream>
using namespace std;
int main() {
    int num;
    float fnum;
    double dnum;
    char c;
    bool flag;
    cout << "Enter a number: ";
    cin >> num;
    cout << "Enter a decimal number: ";
    cin >> fnum;
    cout << "Enter a large number: ";
    cin >> dnum;
    cout << "Enter a character: ";
    cin >> c;
    cout << "Integer : " << num << endl;
    cout << "Decimal : " << fnum << endl;
    cout << "Large number : " << dnum << endl;
    cout << "Character : " << c << endl;
}
