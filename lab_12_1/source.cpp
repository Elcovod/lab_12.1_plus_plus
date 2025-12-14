#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void CreateFile(const char* fileName) {
    ofstream fout(fileName, ios::binary);

    int n;
    cout << "Введіть кількість чисел для запису у файл: ";
    cin >> n;

    double num;
    cout << "Введіть " << n << " дійсних чисел:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> num;
        // Запис числа у бінарному форматі
        fout.write((char*)&num, sizeof(double));
    }
    fout.close();
    cout << "Файл успішно створено.\n" << endl;
}

void PrintFile(const char* fileName) {
    ifstream fin(fileName, ios::binary);

    double num;
    cout << "Вміст файлу " << fileName << ":" << endl;
    // Зчитування по одному числу, поки не кінець файлу
    while (fin.read((char*)&num, sizeof(double))) {
        cout << num << "  ";
    }
    cout << endl << endl;
    fin.close();
}

void ProcessFile(const char* inFileName, const char* outFileName) {
    ifstream fin(inFileName, ios::binary);
    if (!fin) {
        cerr << "Помилка відкриття вхідного файлу!" << endl;
        return;
    }

    ofstream fout(outFileName, ios::binary);
    if (!fout) {
        cerr << "Помилка створення вихідного файлу!" << endl;
        fin.close();
        return;
    }

    double num;
    int count = 0;

    // Читаємо з вхідного файлу по одному числу
    while (fin.read((char*)&num, sizeof(double))) {
        if (num > 0) {
            fout.write((char*)&num, sizeof(double));
            count++;
        }
    }

    fin.close();
    fout.close();
    cout << "Опрацювання завершено. Знайдено " << count << " чисел, що відповідають умові.\n" << endl;
}

int main() {
    system("chcp 1251 > nul");

    char inputName[100];
    char outputName[100];

    cout << "Введіть ім'я вхідного файлу (наприклад, data.bin): ";
    cin >> inputName;

    cout << "Введіть ім'я результуючого файлу (наприклад, result.bin): ";
    cin >> outputName;

    CreateFile(inputName);

    cout << "--- Початковий файл ---" << endl;
    PrintFile(inputName);

    ProcessFile(inputName, outputName);

    cout << "--- Результуючий файл (числа > 0) ---" << endl;
    PrintFile(outputName);

    return 0;
}