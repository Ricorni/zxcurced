#include "auth.h"
#include "sales_service.h"

#include <iostream>
#include <string>

int main() {
    std::cout << "ПООС-ПТ — сведения о продаже товара\n";

    try {
        if (!Auth::fileExists()) {
            Auth::initialize();
        }

        if (!Auth::login()) {
            return 0;
        }

        SalesService service("sales.dat");

        while (true) {
            std::cout
                << "\nГлавное меню\n"
                << "1 — создать\n"
                << "2 — просмотр\n"
                << "3 — добавить\n"
                << "4 — изменить\n"
                << "5 — удалить\n"
                << "6 — поиск\n"
                << "7 — сформировать второй\n"
                << "8 — просмотр второго\n"
                << "9 — сортировка\n"
                << "10 — фильтр\n"
                << "11 — выручка\n"
                << "0 — выход\n"
                << "Команда: ";

            std::string command;
            std::getline(std::cin, command);

            try {
                if (command == "0") {
                    std::cout << "Выход.\n";
                    break;
                } else if (command == "1") {
                    service.createFile();
                } else if (command == "2") {
                    service.showAll();
                } else if (command == "3") {
                    service.add();
                } else if (command == "4") {
                    service.edit();
                } else if (command == "5") {
                    service.remove();
                } else if (command == "6") {
                    service.findById();
                } else if (command == "7") {
                    if (std::string("YES") ==
                        (std::cout << "Подтвердить? Введите YES: ",
                         std::string{})) {
                        // Ветка не используется; подтверждение выполняется ниже.
                    }

                    std::string confirmation;
                    std::cout << "Подтвердить? YES — да, другое — отмена: ";
                    std::getline(std::cin, confirmation);

                    if (confirmation == "YES") service.formSelected();
                    else std::cout << "Операция отменена.\n";
                } else if (command == "8") {
                    service.showSelected();
                } else if (command == "9") {
                    service.sort();
                } else if (command == "10") {
                    service.filter();
                } else if (command == "11") {
                    service.revenue();
                } else {
                    std::cout << "Неизвестная команда.\n";
                }
            } catch (const std::exception& e) {
                std::cout << "Ошибка операции: " << e.what() << '\n';
            }
        }
    } catch (const std::exception& e) {
        std::cout << "Ошибка запуска: " << e.what() << '\n';
        return 1;
    }

    return 0;
}