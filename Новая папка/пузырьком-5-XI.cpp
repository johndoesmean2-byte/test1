#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

struct Student {
    string lastName;
    string firstName;
    string patronymic;
    int birthYear;
    int grades[5];
    
    int sumGrades() const {
        int sum = 0;
        for (int i = 0; i < 5; i++) sum += grades[i];
        return sum;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    
    ifstream in("input.txt");
    ofstream out("output.txt");
    
    int groupNumber;
    in >> groupNumber;
    
    vector<Student> students;
    string lastName, firstName, patronymic;
    int birthYear;
    int grades[5];
    
    while (in >> lastName >> firstName >> patronymic >> birthYear) {
        Student s;
        s.lastName = lastName;
        s.firstName = firstName;
        s.patronymic = patronymic;
        s.birthYear = birthYear;
        for (int i = 0; i < 5; i++) in >> s.grades[i];
        students.push_back(s);
    }
    
    for (int i = 0; i < students.size() - 1; i++) {
        for (int j = 0; j < students.size() - 1 - i; j++) {
            if (students[j].sumGrades() < students[j + 1].sumGrades()) {
                swap(students[j], students[j + 1]);
            }
        }
    }
    
    out << "Группа: " << groupNumber << endl;
    out << "------------------------------------------------------------" << endl;
    out << left << setw(20) << "Фамилия" 
        << setw(15) << "Имя" 
        << setw(15) << "Отчество" 
        << setw(10) << "Год" 
        << setw(10) << "Сумма" << endl;
    out << "------------------------------------------------------------" << endl;
    
    for (const auto& s : students) {
        out << left << setw(20) << s.lastName 
            << setw(15) << s.firstName 
            << setw(15) << s.patronymic 
            << setw(10) << s.birthYear
            << setw(10) << s.sumGrades() << endl;
    }
    
    in.close();
    out.close();
    
    cout << "Готово! Результат в output.txt" << endl;
    return 0;
}
  