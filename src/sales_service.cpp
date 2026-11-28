#include "sales_service.h"
#include "input.h"
#include "storage.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>

double saleTotal(const Sale& sale) {
    return sale.quantity * sale.price;
}

SalesService::SalesService(std::string fileName)
    : fileName_(std::move(fileName)) {}

void SalesService::printHeader() {
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(24) << "Наименование"
              << std::setw(14) << "Дата"
              << std::setw(12) << "Количество"
              << std::setw(14) << "Цена, руб."
              << "Сумма, руб.\n";
}

void SalesService::printSale(const Sale& sale) {
    std::cout << std::left
              << std::setw(8)  << sale.id
              << std::setw(24) << sale.name
              << std::setw(14) << sale.date
              << std::setw(12) << sale.quantity
              << std::setw(14) << std::fixed << std::setprecision(2)
              << sale.price
              << saleTotal(sale) << '\n';
}

void SalesService::printSales(const std::vector<Sale>& sales) {
    if (sales.empty()) {
        std::cout << "Файл пуст.\n";
        return;
    }

    printHeader();
    for (const Sale& sale : sales) printSale(sale);
}

void SalesService::createFile() {
    if (!Input::yes("Подтвердить? YES — да, другое — отмена: ")) {
        std::cout << "Операция отменена.\n";
        return;
    }

    std::vector<Sale> sales;
    int count = Input::integer("Количество записей [0..100000]: ", 0, 100000);

    for (int i = 0; i < count; ++i) {
        std::cout << "\nЗапись " << i + 1 << ":\n";
        Sale sale = Input::sale();

        if (std::any_of(sales.begin(), sales.end(),
                        [&](const Sale& item) { return item.id == sale.id; })) {
            std::cout << "ID уже существует. Введите запись заново.\n";
            --i;
            continue;
        }

        sales.push_back(std::move(sale));
    }

    Storage::writeAtomic(fileName_, sales);
    std::cout << "Файл создан.\n";
}

void SalesService::showAll() const {
    printSales(Storage::read(fileName_));
}

void SalesService::add() {
    auto sales = Storage::read(fileName_);
    Sale sale = Input::sale();

    for (const Sale& item : sales) {
        if (item.id == sale.id) {
            std::cout << "ID уже существует.\n";
            return;
        }
    }

    sales.push_back(std::move(sale));
    Storage::writeAtomic(fileName_, sales);
    std::cout << "Запись добавлена.\n";
}

void SalesService::edit() {
    auto sales = Storage::read(fileName_);
    const int id = Input::integer("ID записи: ", 1, 2147483647);

    // Изменяется только выбранная запись; остальные копируются без изменений.
    auto it = std::find_if(sales.begin(), sales.end(),
                           [&](const Sale& s) { return s.id == id; });

    if (it == sales.end()) {
        std::cout << "Совпадений нет.\n";
        return;
    }

    if (!Input::yes("Подтвердить? YES — да, другое — отмена: ")) {
        std::cout << "Операция отменена.\n";
        return;
    }

    Sale replacement = Input::sale(false);
    replacement.id = id;
    *it = std::move(replacement);

    Storage::writeAtomic(fileName_, sales);
    std::cout << "Запись изменена.\n";
}

void SalesService::remove() {
    auto sales = Storage::read(fileName_);
    const int id = Input::integer("ID записи: ", 1, 2147483647);

    auto it = std::find_if(sales.begin(), sales.end(),
                           [&](const Sale& s) { return s.id == id; });

    if (it == sales.end()) {
        std::cout << "Совпадений нет.\n";
        return;
    }

    if (!Input::yes("Подтвердить? YES — да, другое — отмена: ")) {
        std::cout << "Операция отменена.\n";
        return;
    }

    sales.erase(it);
    Storage::writeAtomic(fileName_, sales);
    std::cout << "Запись удалена.\n";
}

void SalesService::findById() const {
    const auto sales = Storage::read(fileName_);
    const int id = Input::integer("Ключ поиска — ID: ", 1, 2147483647);

    bool found = false;
    for (const Sale& sale : sales) {
        if (sale.id == id) {
            if (!found) printHeader();
            printSale(sale);
            found = true;
        }
    }

    if (!found) std::cout << "Совпадений нет.\n";
}

void SalesService::formSelected() const {
    const auto sales = Storage::read(fileName_);
    std::vector<Sale> selected;

    for (const Sale& sale : sales) {
        if (sale.quantity >= 10) selected.push_back(sale);
    }

    Storage::writeAtomic("selected_sales.dat", selected);
    std::cout << "Второй файл сформирован: количество >= 10.\n";
}

void SalesService::showSelected() const {
    printSales(Storage::read("selected_sales.dat"));
}

void SalesService::sort() {
    auto sales = Storage::read(fileName_);

    const int field = Input::integer(
        "Поле: 1 ID, 2 наименование, 3 дата, 4 количество, 5 цена, 6 сумма: ",
        1, 6);
    const int direction = Input::integer(
        "Направление: 1 возрастание, 2 убывание: ", 1, 2);

    auto less = [field](const Sale& a, const Sale& b) {
        switch (field) {
            case 1: return a.id < b.id;
            case 2: return a.name < b.name;
            case 3: return a.date < b.date;
            case 4: return a.quantity < b.quantity;
            case 5: return a.price < b.price;
            default: return saleTotal(a) < saleTotal(b);
        }
    };

    std::stable_sort(sales.begin(), sales.end(),
        [&](const Sale& a, const Sale& b) {
            return direction == 1 ? less(a, b) : less(b, a);
        });

    printSales(sales);

    if (Input::yes("Сохранить сортировку? YES — да, другое — нет: ")) {
        Storage::writeAtomic(fileName_, sales);
        std::cout << "Сортировка сохранена.\n";
    }
}

void SalesService::filter() const {
    const auto sales = Storage::read(fileName_);
    const int minQuantity =
        Input::integer("Минимальное количество [0..1000000]: ", 0, 1000000);
    const int maxQuantity =
        Input::integer("Максимальное количество [минимум..1000000]: ",
                       minQuantity, 1000000);

    std::vector<Sale> filtered;
    for (const Sale& sale : sales) {
        if (sale.quantity >= minQuantity && sale.quantity <= maxQuantity) {
            filtered.push_back(sale);
        }
    }

    printSales(filtered);
}

void SalesService::revenue() const {
    const auto sales = Storage::read(fileName_);

    if (sales.empty()) {
        std::cout << "Файл пуст.\n";
        return;
    }

    double total = 0;
    const Sale* maximum = &sales.front();

    for (const Sale& sale : sales) {
        total += saleTotal(sale);

        // При равенстве остаётся первая запись в файле.
        if (saleTotal(sale) > saleTotal(*maximum)) {
            maximum = &sale;
        }
    }

    std::cout << "Количество продаж: " << sales.size() << '\n'
              << "Общая выручка: " << std::fixed << std::setprecision(2)
              << total << " руб.\n"
              << "Продажа с максимальной суммой:\n";

    printHeader();
    printSale(*maximum);
}