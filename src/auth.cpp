#include "auth.h"
#include "input.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <openssl/sha.h>
#include <random>
#include <sstream>
#include <stdexcept>

namespace {
const char* AUTH_FILE = "data/auth.dat";
}

bool Auth::fileExists() {
    std::ifstream file(AUTH_FILE, std::ios::binary);
    return file.good();
}

std::string Auth::sha256(const std::string& text) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(text.data()),
           text.size(), hash);

    std::ostringstream out;
    out << std::hex << std::setfill('0');

    for (unsigned char byte : hash) {
        out << std::setw(2) << static_cast<int>(byte);
    }

    return out.str();
}

std::string Auth::makeSalt() {
    std::random_device rd;
    std::mt19937_64 generator(rd());

    std::ostringstream out;
    out << std::hex << generator() << generator();
    return out.str();
}

void Auth::initialize() {
    std::cout << "Первичная настройка учётных данных.\n";

    const std::string login = Input::line("Новый логин: ");
    if (login.empty() || login == "/") {
        throw std::runtime_error("настройка отменена");
    }

    while (true) {
        const std::string password = Input::line("Новый пароль: ");
        const std::string repeated = Input::line("Повтор пароля: ");

        if (password.empty()) {
            std::cout << "Пароль не должен быть пустым.\n";
            continue;
        }

        if (password != repeated) {
            std::cout << "Пароли не совпадают. Повторите ввод.\n";
            continue;
        }

        const std::string salt = makeSalt();
        std::ofstream out(AUTH_FILE, std::ios::binary | std::ios::trunc);

        if (!out) throw std::runtime_error("не удалось создать auth.dat");

        // Сохраняются логин, соль и хеш, но не исходный пароль.
        out << login << '\n' << salt << '\n' << sha256(salt + password) << '\n';

        if (!out) throw std::runtime_error("ошибка записи auth.dat");
        std::cout << "Учётные данные настроены.\n";
        return;
    }
}

bool Auth::login() {
    std::ifstream in(AUTH_FILE, std::ios::binary);
    std::string savedLogin, salt, savedHash;

    if (!in || !std::getline(in, savedLogin) ||
        !std::getline(in, salt) || !std::getline(in, savedHash)) {
        throw std::runtime_error("файл учётных данных повреждён");
    }

    for (int attempt = 1; attempt <= 3; ++attempt) {
        const std::string login = Input::line("Логин (0 — выход): ");
        if (login == "0") return false;

        const std::string password = Input::line("Пароль (/ — отмена входа): ");
        if (password == "/") return false;

        if (login == savedLogin && sha256(salt + password) == savedHash) {
            std::cout << "Вход выполнен.\n";
            return true;
        }

        std::cout << "Неверный логин или пароль.\n";
    }

    std::cout << "Попытки исчерпаны.\n";
    return false;
}