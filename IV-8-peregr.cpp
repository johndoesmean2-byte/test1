#include <iostream>
#include <cmath>
using namespace std;

int F(int x) {
    int absX = abs(x);
    
    if (absX <= 1) {
        return x * x - 1;
    } else if (absX <= 2) {
        return 2 * x - 1;
    } else {
        return x * x * x * x * x - 1;
    }
}

double F(double x) {
    double absX = fabs(x);
    
    if (absX <= 1) {
        return x * x - 1;
    } else if (absX <= 2) {
        return 2 * x - 1;
    } else {
        return pow(x, 5) - 1;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    
    cout << "=== Целые числа (int) ===" << endl;
    cout << "F(0) = " << F(0) << endl;
    cout << "F(1) = " << F(1) << endl;
    cout << "F(2) = " << F(2) << endl;
    cout << "F(3) = " << F(3) << endl;
    cout << "F(-1) = " << F(-1) << endl;
    cout << "F(-2) = " << F(-2) << endl;
    cout << "F(-3) = " << F(-3) << endl;
    
    cout << "\n=== Вещественные числа (double) ===" << endl;
    cout << "F(0.5) = " << F(0.5) << endl;
    cout << "F(1.5) = " << F(1.5) << endl;
    cout << "F(2.5) = " << F(2.5) << endl;
    cout << "F(-1.5) = " << F(-1.5) << endl;
    
    return 0;
}