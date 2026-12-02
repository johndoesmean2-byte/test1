#include <iostream>
#include <iomanip>
using namespace std;

template<typename T>
void inputArray(T** arr, int rows, int cols) {
    cout << "Введите элементы массива:" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << "arr[" << i << "][" << j << "] = ";
            cin >> arr[i][j];
        }
    }
}


template<typename T>
void printArray(T** arr, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << setw(8) << arr[i][j] << " ";
        }
        cout << endl;
    }
}


template<typename T>
void swapColumns(T** arr, int rows, int cols) {
    for (int j = 0; j < cols / 2; j++) {
        int left = j;
        int right = cols - 1 - j;
        
        for (int i = 0; i < rows; i++) {
            T temp = arr[i][left];
            arr[i][left] = arr[i][right];
            arr[i][right] = temp;
        }
    }
}


template<typename T>
T** createArray(int rows, int cols) {
    T** arr = new T*[rows];
    for (int i = 0; i < rows; i++) {
        arr[i] = new T[cols];
    }
    return arr;
}

template<typename T>
void deleteArray(T** arr, int rows) {
    for (int i = 0; i < rows; i++) {
        delete[] arr[i];
    }
    delete[] arr;
}

int main() {
    setlocale(LC_ALL, "Russian");
    
    int rows, cols;
    
    cout << "Введите количество строк: ";
    cin >> rows;
    cout << "Введите количество столбцов: ";
    cin >> cols;
    
    int** arr = createArray<int>(rows, cols);
    
    cout << "\n=== Ввод массива ===" << endl;
    inputArray(arr, rows, cols);
    
    cout << "\n=== Исходный массив ===" << endl;
    printArray(arr, rows, cols);
    
    swapColumns(arr, rows, cols);
    
    cout << "\n=== Массив после замены столбцов ===" << endl;
    printArray(arr, rows, cols);
    
    deleteArray(arr, rows);
    
    return 0;
}