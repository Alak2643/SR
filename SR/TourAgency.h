#pragma once

#include <iostream>
#include <string>
#include <vector>

class TourAgency
{
private:
    std::string name_m;
    int nights_m;
    double cost_m;

public:
    // Конструктор и деструктор
    TourAgency(std::string name, int nights, double cost);
    ~TourAgency();

    // Геттеры
    std::string GetName() const;
    int GetNights() const;
    double GetCost() const;
    double GetCostUSD() const;

    // Сеттеры
    void SetName(std::string name);
    void SetNights(int nights);
    void SetCost(double cost);

    // Методы работы с информацией
    void ShowInfo() const;

    // Статические методы работы со списком путёвок
    static void ShowAll(const std::vector<TourAgency>& tours);
    static void AddInfo(std::vector<TourAgency>& tours);
    static void ChangeInfo(std::vector<TourAgency>& tours);
    static void DelInfo(std::vector<TourAgency>& tours);
    static double AvgNights(const std::vector<TourAgency>& tours);
};