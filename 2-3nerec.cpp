#include <iostream>
using namespace std;

int countDigits(int n) {
    int count = 0;
    

    if (n == 0) {
        return 1;
    }
    
    if (n < 0) {
        n = - n;
    }
    
    while (n > 0) {
        count++;
        n = n / 10;
    }
    
    return count;
}

int main() {
    int number;
    
    cout << "Введите натуральное число: ";
    cin >> number;
    
    if (number <= 0) {
        cout << "Ошибка! Введите положительное натуральное число." << endl;
        return 1;
    }
    
    cout << "Количество цифр в числе " << number << " = " << countDigits(number) << endl;
    
    return 0;
}