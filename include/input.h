#pragma once

#include "sale.h"
#include <string>

namespace Input {
    std::string line(const std::string& prompt);
    int integer(const std::string& prompt, int minValue, int maxValue);
    double price(const std::string& prompt);
    bool yes(const std::string& prompt);
    bool validDate(const std::string& date);
    bool validName(const std::string& name);
    Sale sale(bool askId = true);
}