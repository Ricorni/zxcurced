#pragma once

#include "sale.h"
#include <string>
#include <vector>

class Storage {
public:
    static std::vector<Sale> read(const std::string& path);
    static void writeAtomic(const std::string& path,
                            const std::vector<Sale>& sales);
    static void append(const std::string& path, const Sale& sale);
};