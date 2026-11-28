#pragma once

#include <cstdint>
#include <string>

struct Sale {
    std::int32_t id{};
    std::string name;
    std::string date;       // YYYY-MM-DD
    std::int32_t quantity{};
    double price{};
};

double saleTotal(const Sale& sale);