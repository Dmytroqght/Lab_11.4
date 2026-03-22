// Lab_11.4.cpp 

#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <string>
#include <windows.h>

using namespace std;

struct Route {
    char startPoint[50];
    char endPoint[50];
    int routeNumber;
};


void GetValidInt(int& val) {
    while (!(cin >> val)) {
        cin.clear(); 
        while (cin.get() != '\n') continue; 
        cout << "Помилка! Введіть коректне ціле число: ";
    }
}

void AppendRouteToFile(const char* filename) {
    ofstream fout(filename, ios::binary | ios::app);
    if (!fout) {
        cerr << "Помилка відкриття файлу для запису!\n";
        return;
    }

    Route r;
    cout << "Введіть назву початкового пункту: ";
    cin >> r.startPoint;
    cout << "Введіть назву кінцевого пункту: ";
    cin >> r.endPoint;
    cout << "Введіть номер маршруту: ";
    GetValidInt(r.routeNumber);

    fout.write((char*)&r, sizeof(Route));
    cout << "-> Маршрут успішно додано!\n";
}

void PrintRoutesFile(const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cerr << "Помилка відкриття файлу (або файл ще не створений)!\n";
        return;
    }

    fin.seekg(0, ios::end);
    if (fin.tellg() == 0) {
        cout << "Файл порожній!\n";
        return;
    }
    fin.seekg(0, ios::beg);

    int width = 56;
    cout << "\n" << string(width, '=') << "\n";
    cout << "| " << left << setw(18) << "Початковий пункт"
        << " | " << left << setw(18) << "Кінцевий пункт"
        << " | " << right << setw(10) << "№ маршр." << " |\n";
    cout << string(width, '-') << "\n";

    Route r;
    while (fin.read((char*)&r, sizeof(Route))) {
        cout << "| " << left << setw(18) << r.startPoint
            << " | " << left << setw(18) << r.endPoint
            << " | " << right << setw(10) << r.routeNumber << " |\n";
    }
    cout << string(width, '=') << "\n\n";
}
void SortRoutesByNumber(const char* filename) {
    fstream f(filename, ios::binary | ios::in | ios::out);
    if (!f) return;

    f.seekg(0, ios::end);
    int count = static_cast<int>(f.tellg() / sizeof(Route));
    if (count < 2) return; 

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            Route r1, r2;
            f.seekg(j * sizeof(Route));
            f.read((char*)&r1, sizeof(Route));
            f.read((char*)&r2, sizeof(Route));

            if (r1.routeNumber > r2.routeNumber) {
                f.seekp(j * sizeof(Route));
                f.write((char*)&r2, sizeof(Route));
                f.write((char*)&r1, sizeof(Route));
            }
        }
    }
}

void FindRoutesByPoint(const char* sourceFilename, const char* resultFilename, const char* targetPoint, int& foundCount) {
    ifstream fin(sourceFilename, ios::binary);
    ofstream fout(resultFilename, ios::binary); 
    foundCount = 0;

    if (!fin || !fout) return;

    Route r;
    while (fin.read((char*)&r, sizeof(Route))) {
        if (strcmp(r.startPoint, targetPoint) == 0 || strcmp(r.endPoint, targetPoint) == 0) {
            fout.write((char*)&r, sizeof(Route));
            foundCount++;
        }
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char filename[100];
    const char* tempFilename = "temp_search_results.bin";
    cout << "Введіть ім'я файлу маршрутів (наприклад, routes.bin): ";
    cin >> filename;
    ofstream checkFile(filename, ios::app);
    checkFile.close();

    int choice;
    do {
        cout << "\n--- МЕНЮ (МАРШРУТИ) ---\n";
        cout << "1. Додати новий маршрут\n";
        cout << "2. Вивести всі маршрути на екран\n";
        cout << "3. Відсортувати маршрути за номером (фізично у файлі)\n";
        cout << "4. Знайти маршрути за назвою пункту\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        GetValidInt(choice);

        switch (choice) {
        case 1:
            AppendRouteToFile(filename);
            break;
        case 2:
            PrintRoutesFile(filename);
            break;
        case 3:
            SortRoutesByNumber(filename);
            cout << "-> Файл успішно відсортовано за номерами маршрутів.\n";
            break;
        case 4: {
            char searchPoint[50];
            int count = 0;
            cout << "Введіть назву пункту (початкового або кінцевого): ";
            cin >> searchPoint;

            FindRoutesByPoint(filename, tempFilename, searchPoint, count);

            if (count > 0) {
                cout << "\n-> Знайдено маршрутів: " << count << ".\n";
                PrintRoutesFile(tempFilename);
            }
            else {
                cout << "\n-> Маршрутів, які починаються або закінчуються у пункті '"
                    << searchPoint << "', не знайдено!\n";
            }
            break;
        }
        case 0:
            cout << "Завершення роботи...\n";
            remove(tempFilename);
            break;
        default:
            cout << "Помилка! Невірний пункт меню.\n";
        }
    } while (choice != 0);

    return 0;
}