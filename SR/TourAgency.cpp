#include "TourAgency.h"
#include <stdexcept>
#include <limits>

using namespace std;

// Конструктор и деструктор
TourAgency::TourAgency(string name, int nights, double cost)
{
    SetName(name);
    SetNights(nights);
    SetCost(cost);
}
TourAgency::~TourAgency()
{
    cout << "Вызван деструктор.\n";
}

// Геттеры
string TourAgency::GetName() const { return name_m; }
int TourAgency::GetNights() const { return nights_m; }
double TourAgency::GetCost() const { return cost_m; }
double TourAgency::GetCostUSD() const { return cost_m / 80.0; }

// Сеттеры
void TourAgency::SetName(string name)
{
    if (name.empty())
        throw invalid_argument("Название страны не может быть пустым.");

    name_m = name;
}
void TourAgency::SetNights(int nights)
{
    if (nights < 0)
        throw invalid_argument("Количество ночей не может быть отрицательным.");

    nights_m = nights;
}
void TourAgency::SetCost(double cost)
{
    if (cost < 0)
        throw invalid_argument("Стоимость не может быть отрицательной.");

    cost_m = cost;
}

// Вывод информации об одной путёвке
void TourAgency::ShowInfo() const
{
    cout << "Название: " << GetName() << endl;
    cout << "Количество ночей: " << GetNights() << endl;
    cout << "Стоимость: " << GetCost() << " руб. | " << GetCostUSD() << " USD" << endl;
}

// Вывод всех путёвок
void TourAgency::ShowAll(const vector<TourAgency>& tours)
{
    if (tours.empty())
    {
        cout << "\nСписок путёвок пуст!\n";
    }
    else
    {
        cout << "\n==== СПИСОК ПУТЁВОК ====\n";

        for (int i = 0; i < tours.size(); i++)
        {
            cout << "\nЗапись " << i + 1 << endl;
            tours[i].ShowInfo();
        }
    }
}
// Добавление записи
void TourAgency::AddInfo(vector<TourAgency>& tours)
{
    string name;
    int nights;
    double cost;

    cout << "\nВведите название страны: ";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, name);

    cout << "Введите количество ночей: ";

    if (!(cin >> nights))
    {
        cout << "Некорректное значение!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Введите стоимость: ";

    if (!(cin >> cost))
    {
        cout << "Некорректное значение!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    try
    {
        tours.emplace_back(name, nights, cost);
        cout << "Запись успешно добавлена!\n";
    }
    catch (const invalid_argument& e)
    {
        cout << "Ошибка: " << e.what() << endl;
    }
}
// Изменение записи
void TourAgency::ChangeInfo(vector<TourAgency>& tours)
{
    if (tours.empty())
    {
        cout << "\nСписок путёвок пуст!\n";
        return;
    }

    ShowAll(tours);

    int number;

    cout << "\nВведите номер записи для изменения: ";

    if (!(cin >> number))
    {
        cout << "Некорректный ввод!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (number < 1 || number > tours.size())
    {
        cout << "Такой записи не существует!\n";
        return;
    }

    int choice;

    cout << "\nЧто хотите изменить?\n";
    cout << "1. Название страны\n";
    cout << "2. Количество ночей\n";
    cout << "3. Стоимость\n";
    cout << "Ваш выбор: ";

    if (!(cin >> choice))
    {
        cout << "Некорректный ввод!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    try
    {
        switch (choice)
        {
        case 1:
        {
            string name;

            cout << "Введите новое название страны: ";

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, name);

            tours[number - 1].SetName(name);
            break;
        }
        case 2:
        {
            int nights;

            cout << "Введите новое количество ночей: ";

            if (!(cin >> nights))
            {
                cout << "Некорректное значение!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return;
            }

            tours[number - 1].SetNights(nights);
            break;
        }
        case 3:
        {
            double cost;

            cout << "Введите новую стоимость: ";

            if (!(cin >> cost))
            {
                cout << "Некорректное значение!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return;
            }

            tours[number - 1].SetCost(cost);
            break;
        }
        default:
            cout << "Неверный пункт меню!\n";
            return;
        }

        cout << "Информация успешно изменена!\n";
    }
    catch (const invalid_argument& e)
    {
        cout << "Ошибка: " << e.what() << endl;
    }
}
// Удаление записи
void TourAgency::DelInfo(vector<TourAgency>& tours)
{
    if (tours.empty())
    {
        cout << "\nСписок путёвок пуст!\n";
        return;
    }

    ShowAll(tours);

    int number;

    cout << "\nВведите номер записи для удаления: ";

    if (!(cin >> number))
    {
        cout << "Некорректный ввод!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (number < 1 || number > tours.size())
    {
        cout << "Такой записи не существует!\n";
        return;
    }

    tours.erase(tours.begin() + number - 1);

    cout << "Запись успешно удалена!\n";
}

// Расчёт среднего количества ночей
double TourAgency::AvgNights(const vector<TourAgency>& tours)
{
    if (tours.empty())
        return 0;

    double sum = 0;

    for (int i = 0; i < tours.size(); i++)
    {
        sum += tours[i].GetNights();
    }

    return sum / tours.size();
}