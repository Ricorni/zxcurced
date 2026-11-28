#include "input.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <regex>
#include <sstream>

namespace Input {

std::string line(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int integer(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        const std::string value = line(prompt);

        try {
            std::size_t pos = 0;
            const int number = std::stoi(value, &pos);

            if (pos == value.size() &&
                number >= minValue && number <= maxValue) {
                return number;
            }
        } catch (...) {
        }

        std::cout << "Неверное значение. Допустимый диапазон: "
                  << minValue << ".." << maxValue << ".\n";
    }
}

double price(const std::string& prompt) {
    while (true) {
        std::string value = line(prompt);

        // Разрешаем ввод десятичной запятой.
        for (char& c : value) {
            if (c == ',') c = '.';
        }

        try {
            std::size_t pos = 0;
            const double number = std::stod(value, &pos);

            if (pos == value.size() && std::isfinite(number) && number >= 0) {
                return number;
            }
        } catch (...) {
        }

        std::cout << "Неверное значение цены. Введите число не меньше 0.\n";
    }
}

bool yes(const std::string& prompt) {
    return line(prompt) == "YES";
}

bool validDate(const std::string& date) {
    static const std::regex pattern(R"(^\d{4}-\d{2}-\d{2}$)");
    if (!std::regex_match(date, pattern)) return false;

    const int year = std::stoi(date.substr(0, 4));
    const int month = std::stoi(date.substr(5, 2));
    const int day = std::stoi(date.substr(8, 2));

    if (year < 1900 || year > 2100 || month < 1 || month > 12) {
        return false;
    }

    const int daysInMonth[] = {
        31, (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) ? 29 : 28,
        31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };

    return day >= 1 && day <= daysInMonth[month - 1];
}

bool validName(const std::string& name) {
    return !name.empty() && name.size() <= 120;
}

Sale sale(bool askId) {
    Sale result;

    if (askId) {
        result.id = integer("ID [1..2147483647]: ", 1, 2147483647);
    }

    while (true) {
        result.name = line("Наименование [1..120 байт UTF-8]: ");
        if (validName(result.name)) break;
        std::cout << "Неверное значение поля. Повторите ввод.\n";
    }

    while (true) {
        result.date = line("Дата [ГГГГ-ММ-ДД, 1900..2100]: ");
        if (validDate(result.date)) break;
        std::cout << "Неверное значение поля. Повторите ввод.\n";
    }

    result.quantity = integer("Количество [1..1000000]: ", 1, 1000000);
    result.price = price("Цена за единицу, руб.: ");

    return result;
}

} // namespace Input