#include <iostream>
using namespace std;
int addition(int a, int b) {
    return a + b;
}
int main() {
    int x, y;
    cout << "Enter two numbers ";
    cin >> x >>;
    cin >> y>>;
    int sum = addition(x, y);
    cout << "Sum is " << sum << endl;
    return 0;
}
