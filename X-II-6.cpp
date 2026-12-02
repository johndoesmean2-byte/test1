#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// Структура для хранения данных о пассажире
struct Passenger {
    // Члены-данные
    string fullName;
    int itemCount;
    double totalWeight;
    
    // Члены-функции
    // Конструктор
    Passenger(string name = "", int count = 0, double weight = 0.0) 
        : fullName(name), itemCount(count), totalWeight(weight) {}
    
    // Функция для вычисления среднего веса одной вещи
    double averageWeight() const {
        if (itemCount == 0) return 0;
        return totalWeight / itemCount;
    }
    
    // Функция для вывода данных в файл
    void printToFile(ofstream& out) const {
        out << left << setw(25) << fullName 
            << setw(15) << itemCount 
            << setw(15) << fixed << setprecision(2) << totalWeight 
            << setw(15) << fixed << setprecision(2) << averageWeight() << endl;
    }
    
    // Функция для проверки, нужно ли удалить пассажира
    bool shouldRemove(double minAverage) const {
        return averageWeight() < minAverage;
    }
};

// Функция для чтения данных из файла
vector<Passenger> readFromFile(const string& filename) {
    vector<Passenger> passengers;
    ifstream file(filename);
    
    if (!file.is_open()) {
        cout << "Ошибка: не удалось открыть файл " << filename << endl;
        return passengers;
    }
    
    string name;
    int count;
    double weight;
    
    while (file >> ws && getline(file, name)) {
        file >> count >> weight;
        file.ignore(); // игнорируем символ новой строки
        passengers.push_back(Passenger(name, count, weight));
    }
    
    file.close();
    return passengers;
}

// Функция для записи данных в файл
void writeToFile(const string& filename, const vector<Passenger>& passengers, double minAverage) {
    ofstream file(filename);
    
    if (!file.is_open()) {
        cout << "Ошибка: не удалось создать файл " << filename << endl;
        return;
    }
    
    // Заголовок
    file << left << setw(25) << "ФИО пассажира" 
         << setw(15) << "Количество вещей" 
         << setw(15) << "Общий вес" 
         << setw(15) << "Средний вес" << endl;
    file << string(70, '-') << endl;
    
    // Выводим только тех, у кого средний вес >= заданного
    for (const auto& p : passengers) {
        if (!p.shouldRemove(minAverage)) {
            p.printToFile(file);
        }
    }
    
    file.close();
}

// Функция для вывода на экран
void printPassengers(const vector<Passenger>& passengers) {
    cout << left << setw(25) << "ФИО пассажира" 
         << setw(15) << "Количество" 
         << setw(15) << "Общий вес" 
         << setw(15) << "Средний вес" << endl;
    cout << string(70, '-') << endl;
    
    for (const auto& p : passengers) {
        cout << left << setw(25) << p.fullName 
             << setw(15) << p.itemCount 
             << setw(15) << fixed << setprecision(2) << p.totalWeight 
             << setw(15) << fixed << setprecision(2) << p.averageWeight() << endl;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    
    string inputFile = "input.txt";
    string outputFile = "output.txt";
    double minAverage;
    
    // Читаем данные из файла
    vector<Passenger> passengers = readFromFile(inputFile);
    
    if (passengers.empty()) {
        cout << "Файл пуст или не найден!" << endl;
        return 1;
    }
    
    cout << "=== ИСХОДНАЯ БАГАЖНАЯ ВЕДОМОСТЬ ===" << endl;
    printPassengers(passengers);
    
    // Вводим минимальный средний вес
    cout << "\nВведите минимальный средний вес для удаления: ";
    cin >> minAverage;
    
    // Записываем в новый файл
    writeToFile(outputFile, passengers, minAverage);
    
    // Выводим результат
    cout << "\n=== РЕЗУЛЬТАТ ===" << endl;
    cout << "Данные записаны в файл " << outputFile << endl;
    cout << "Удалены пассажиры со средним весом < " << minAverage << endl;
    
    // Показываем итоговую ведомость
    cout << "\n=== ИТОГОВАЯ БАГАЖНАЯ ВЕДОМОСТЬ ===" << endl;
    vector<Passenger> result;
    for (const auto& p : passengers) {
        if (!p.shouldRemove(minAverage)) {
            result.push_back(p);
        }
    }
    printPassengers(result);
    
    return 0;
}
