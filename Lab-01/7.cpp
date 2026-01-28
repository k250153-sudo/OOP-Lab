#include <iostream>
using namespace std;
void square(int num) {
    cout << "Square is: " << num * num << endl;
}
int main() {
    int num;
    cout << "input num: ";
    cin >> num;
    square(num);
    return 0;
}