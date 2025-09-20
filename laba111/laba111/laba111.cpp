#include <iostream>
#include <string>
#include <windows.h>
#include <iomanip>
#include <locale>

class TelevisionStore {
private:
    static double price; // статическая цена для всех телевизоров
    std::string storeName;
    int salesCount;
    bool validPrice; // флаг валидности цены

public:
    // Конструктор
    TelevisionStore(std::string name, int sales = 0) : storeName(name), salesCount(sales), validPrice(true) {}

    // Свойства
    void setStoreName(std::string name) {
        storeName = name;
    }

    std::string getStoreName() {
        return storeName;
    }

    void setSalesCount(int sales) {
        salesCount = sales;
    }

    int getSalesCount() {
        return salesCount;
    }

    // Статический метод для установки цены с проверкой
    static void setPrice(double newPrice) {
        if (newPrice >= 1 && newPrice <= 1000000000) {
            price = newPrice;
        }
        else {
            price = -1; // помечаем как невалидную
        }
    }

    static double getPrice() {
        return price;
    }

    // Метод для проверки валидности цены
    bool isValidPrice() {
        return (price >= 1 && price <= 1000000000);
    }

    // Метод для подсчета общей выручки
    double calculateRevenue() {
        if (!isValidPrice()) {
            return -1; // возвращаем ошибку
        }
        return salesCount * price;
    }

    // Метод для отображения информации
    void displayInfo() {
        std::cout << "========================================" << std::endl;
        std::cout << "         ИНФОРМАЦИЯ О МАГАЗИНЕ" << std::endl;
        std::cout << "========================================" << std::endl;

        // Название магазина
        std::cout << "| Название магазина: " << std::left << std::setw(17) << storeName << " |" << std::endl;

        // Цена телевизора
        std::cout << "| Цена телевизора:   " << std::left << std::setw(17);
        if (isValidPrice()) {
            std::cout << price;
        }
        else {
            std::cout << "error";
        }
        std::cout << " |" << std::endl;

        // Количество продаж
        std::cout << "| Количество продаж: " << std::left << std::setw(17);
        if (salesCount >= 0) {
            std::cout << salesCount;
        }
        else {
            std::cout << "error";
        }
        std::cout << " |" << std::endl;

        // Общая выручка
        std::cout << "| Общая выручка:     " << std::left << std::setw(17);
        if (isValidPrice() && salesCount >= 0) {
            std::cout << calculateRevenue();
        }
        else {
            std::cout << "error";
        }
        std::cout << " |" << std::endl;

        std::cout << "========================================" << std::endl;
    }
};

// Инициализация статической переменной
double TelevisionStore::price = 0.0;

int main() {
    // Настройка для русского языка
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, "Russian");

    std::cout << "=== ИНТЕРНЕТ-МАГАЗИН ТЕЛЕВИЗОРОВ ===" << std::endl;
    std::cout << std::endl;

    // Установка неверной цены телевизора (для демонстрации ошибки)
    TelevisionStore::setPrice(44500.0); // неверная цена

    // Создание объекта магазина
    TelevisionStore myStore("ТехноМир", 15);

    // Отображение информации
    myStore.displayInfo();

    // Вывод сообщения об ошибке, если цена неверная
    if (!myStore.isValidPrice()) {
        std::cout << "неверная цена" << std::endl;
    }

    std::cout << std::endl;
    std::cout << "Нажмите Enter для выхода...";
    std::cin.get();

    return 0;
}