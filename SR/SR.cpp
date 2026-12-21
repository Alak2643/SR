#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <clocale>
#include <windows.h>
#include "TourAgency.h"

using namespace std;

// Чтение данных из файла
void LoadInfo(vector<TourAgency>& tours)
{
    ifstream file("tours.txt");

    if (!file.is_open())
        return;

    tours.clear();

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);

        string name;
        string nightsStr;
        string costStr;

        if (getline(ss, name, ';') && getline(ss, nightsStr, ';') && getline(ss, costStr, ';'))
        {
            try
            {
                int nights = stoi(nightsStr);
                double cost = stod(costStr);

                tours.emplace_back(name, nights, cost);
            }
            catch (...)
            {
                cout << "Ошибка чтения записи из файла!\n";
            }
        }
    }

    file.close();
}

// Сохранение данных в файл
void SaveInfo(const vector<TourAgency>& tours)
{
    ofstream file("tours.txt");

    if (!file.is_open())
    {
        cout << "Не удалось открыть файл!\n";
        return;
    }

    for (int i = 0; i < tours.size(); i++)
    {
        file << tours[i].GetName() << ";" << tours[i].GetNights() << ";" << tours[i].GetCost() << endl;
    }

    file.close();
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    vector<TourAgency> tours;

    LoadInfo(tours);

    if (tours.empty())
    {
        tours.emplace_back("Польша", 7, 120000);
        tours.emplace_back("Германия", 10, 150000);
        tours.emplace_back("Италия", 8, 120000);
        tours.emplace_back("Франция", 12, 110000);
        tours.emplace_back("Чехия", 7, 100000);
    }

    cout << "\n==== СТОИМОСТЬ В ДОЛЛАРАХ ====\n";

    for (int i = 0; i < tours.size(); i++)
    {
        cout << tours[i].GetName() << ": " << tours[i].GetCostUSD() << " USD" << endl;
    }

    int choice;

    do
    {
        cout << "\n==== ТУРИСТИЧЕСКОЕ АГЕНТСТВО ====\n";
        cout << "1. Вывести все записи\n";
        cout << "2. Добавить запись\n";
        cout << "3. Изменить запись\n";
        cout << "4. Удалить запись\n";
        cout << "0. Выход\n";

        cout << "Выберите действие: ";

        if (!(cin >> choice))
        {
            cout << "Некорректный ввод! Программа завершена.\n";
            return 0;
        }

        switch (choice)
        {
        case 1:
            TourAgency::ShowAll(tours);
            cout << "\nСреднее количество ночей: " << TourAgency::AvgNights(tours) << endl;
            break;
        case 2:
            TourAgency::AddInfo(tours);
            SaveInfo(tours);
            break;
        case 3:
            TourAgency::ChangeInfo(tours);
            SaveInfo(tours);
            break;
        case 4:
            TourAgency::DelInfo(tours);
            SaveInfo(tours);
            break;
        case 0:
            cout << "Выход из программы.\n";
            break;
        default:
            cout << "Неверный пункт меню!\n";
            break;
        }
    } while (choice != 0);

    return 0;
}