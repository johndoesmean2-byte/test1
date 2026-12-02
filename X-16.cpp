#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

struct Passenger {
    string fullName;
    int itemCount;
    double totalWeight;
    
    Passenger(string name = "", int count = 0, double weight = 0.0) 
        : fullName(name), itemCount(count), totalWeight(weight) {}
    
    double averageWeight() const {
        if (itemCount == 0) return 0;
        return totalWeight / itemCount;
    }
    
    void printToFile(ofstream& out) const {
        out << left << setw(25) << fullName 
            << setw(15) << itemCount 
            << setw(15) << fixed << setprecision(2) << totalWeight 
            << setw(15) << fixed << setprecision(2) << averageWeight() << endl;
    }
    
    bool shouldRemove(double minAverage) const {
        return averageWeight() < minAverage;
    }
};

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
        file.ignore();
        passengers.push_back(Passenger(name, count, weight));
    }
    
    file.close();
    return passengers;
}

void writeToFile(const string& filename, const vector<Passenger>& passengers, double minAverage) {
    ofstream file(filename);
    
    if (!file.is_open()) {
        cout << "Ошибка! Не удалось создать файл:" << filename << endl;
    }
    
    file << setw(25) << "ФИО пассажира" 
         << setw(15) << "Количество вещей" 
         << setw(15) << "Общий вес" 
         << setw(15) << "Средний вес" << endl;
    file << string(70, '-') << endl;
    
    for (const auto& p : passengers) {
        if (!p.shouldRemove(minAverage)) {
            p.printToFile(file);
        }
    }
    
    file.close();
}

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
    
    vector<Passenger> passengers = readFromFile(inputFile);
    
    if (passengers.empty()) {
        cout << "Файл пуст или не найден!" << endl;
        return 1;
    }
    
    cout << "=== ИСХОДНАЯ БАГАЖНАЯ ВЕДОМОСТЬ ===" << endl;
    printPassengers(passengers);
    
    cout << "\nВведите минимальный средний вес для удаления: ";
    cin >> minAverage;
    
    writeToFile(outputFile, passengers, minAverage);
    
    cout << "\n=== РЕЗУЛЬТАТ ===" << endl;
    cout << "Данные записаны в файл " << outputFile << endl;
    cout << "Удалены пассажиры со средним весом < " << minAverage << endl;
    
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
