#include "storage.h"

#include <cstdio>
#include <fstream>
#include <stdexcept>

namespace {
constexpr char MAGIC[8] = {'P', 'O', 'O', 'S', 'P', 'T', '1', '\0'};
constexpr std::uint32_t VERSION = 1;
constexpr std::uint32_t MAX_RECORDS = 1000000;
constexpr std::uint32_t MAX_NAME_BYTES = 120;

template <typename T>
void writeValue(std::ofstream& out, const T& value) {
    out.write(reinterpret_cast<const char*>(&value), sizeof(T));
    if (!out) throw std::runtime_error("не удалось записать данные");
}

template <typename T>
T readValue(std::ifstream& in) {
    T value{};
    in.read(reinterpret_cast<char*>(&value), sizeof(T));
    if (!in) throw std::runtime_error("файл усечён или повреждён");
    return value;
}

void writeString(std::ofstream& out, const std::string& value) {
    if (value.size() > MAX_NAME_BYTES) {
        throw std::runtime_error("слишком длинное наименование");
    }

    const auto length = static_cast<std::uint32_t>(value.size());
    writeValue(out, length);
    out.write(value.data(), static_cast<std::streamsize>(value.size()));

    if (!out) throw std::runtime_error("не удалось записать строку");
}

std::string readString(std::ifstream& in) {
    const auto length = readValue<std::uint32_t>(in);

    if (length == 0 || length > MAX_NAME_BYTES) {
        throw std::runtime_error("некорректная длина наименования");
    }

    std::string value(length, '\0');
    in.read(value.data(), static_cast<std::streamsize>(length));

    if (!in) throw std::runtime_error("файл усечён при чтении строки");
    return value;
}

void writeHeader(std::ofstream& out, std::uint32_t count) {
    out.write(MAGIC, sizeof(MAGIC));
    writeValue(out, VERSION);
    writeValue(out, count);

    if (!out) throw std::runtime_error("ошибка записи заголовка");
}
}

std::vector<Sale> Storage::read(const std::string& path) {
    std::ifstream in(path, std::ios::binary);

    if (!in) {
        throw std::runtime_error("Файл отсутствует или недоступен: " + path);
    }

    char magic[sizeof(MAGIC)]{};
    in.read(magic, sizeof(magic));

    if (!in || std::string(magic, sizeof(magic)) !=
                   std::string(MAGIC, sizeof(MAGIC))) {
        throw std::runtime_error("неверный заголовок файла");
    }

    const auto version = readValue<std::uint32_t>(in);
    const auto count = readValue<std::uint32_t>(in);

    if (version != VERSION || count > MAX_RECORDS) {
        throw std::runtime_error("неподдерживаемый формат файла");
    }

    std::vector<Sale> result;
    result.reserve(count);

    for (std::uint32_t i = 0; i < count; ++i) {
        Sale sale;
        sale.id = readValue<std::int32_t>(in);
        sale.name = readString(in);
        sale.date = readString(in);
        sale.quantity = readValue<std::int32_t>(in);
        sale.price = readValue<double>(in);

        if (sale.id <= 0 || sale.quantity <= 0 || sale.price < 0) {
            throw std::runtime_error("некорректная запись в файле");
        }

        result.push_back(std::move(sale));
    }

    // После последней записи в корректном файле не должно быть лишних байтов.
    char extra;
    if (in.read(&extra, 1)) {
        throw std::runtime_error("лишние данные после последней записи");
    }

    return result;
}

void Storage::writeAtomic(const std::string& path,
                          const std::vector<Sale>& sales) {
    const std::string tempPath = path + ".tmp";

    {
        std::ofstream out(tempPath, std::ios::binary | std::ios::trunc);
        if (!out) throw std::runtime_error("невозможно создать временный файл");

        writeHeader(out, static_cast<std::uint32_t>(sales.size()));

        for (const Sale& sale : sales) {
            writeValue(out, sale.id);
            writeString(out, sale.name);
            writeString(out, sale.date);
            writeValue(out, sale.quantity);
            writeValue(out, sale.price);
        }

        out.flush();
        if (!out) throw std::runtime_error("ошибка записи временного файла");
    }

    // Замена выполняется только после успешной записи временного файла.
    std::remove(path.c_str());

    if (std::rename(tempPath.c_str(), path.c_str()) != 0) {
        throw std::runtime_error("не удалось заменить исходный файл");
    }
}

void Storage::append(const std::string& path, const Sale& sale) {
    auto sales = read(path);
    sales.push_back(sale);
    writeAtomic(path, sales);
}