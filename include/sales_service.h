#pragma once

#include "sale.h"
#include <string>
#include <vector>

class SalesService {
public:
    explicit SalesService(std::string fileName);

    void createFile();
    void showAll() const;
    void add();
    void edit();
    void remove();
    void findById() const;
    void formSelected() const;
    void showSelected() const;
    void sort();
    void filter() const;
    void revenue() const;

private:
    std::string fileName_;

    static void printHeader();
    static void printSale(const Sale& sale);
    static void printSales(const std::vector<Sale>& sales);
};