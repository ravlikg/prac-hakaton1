#pragma once

#include <iostream>
#include <iomanip>
#include <string>
#include "structures.hpp"
#include "array.hpp"

// таблиця
inline void handleShowTable(const Inventory& inv) {
    if (inv.size == 0) {
        std::cout << "Склад порожній." << std::endl;
        return;
    }

    const int wNum = 4;
    const int wName = 24;
    const int wCat = 12;
    const int wPrice = 12;
    const int wQty = 10;
    const int totalWidth = wNum + wName + wCat + wPrice + wQty;

    std::cout << std::string(totalWidth, '-') << "\n";
    std::cout << std::left
              << std::setw(wNum) << "№"
              << std::setw(wName) << "Назва"
              << std::setw(wCat) << "Категорія"
              << std::right
              << std::setw(wPrice) << "Ціна (грн)"
              << std::setw(wQty) << "К-сть" << "\n";
    std::cout << std::string(totalWidth, '-') << "\n";

    for (int i = 0; i < inv.size; ++i) {
        std::string displayName = inv.items[i].name;
        if (displayName.size() >= static_cast<size_t>(wName)) {
            displayName = displayName.substr(0, wName - 4) + "...";
        }

        std::cout << std::left
                  << std::setw(wNum) << (i + 1)
                  << std::setw(wName) << displayName
                  << std::setw(wCat) << categoryToString(inv.items[i].category)
                  << std::right << std::fixed << std::setprecision(2)
                  << std::setw(wPrice) << inv.items[i].price
                  << std::setw(wQty) << inv.items[i].quantity << "\n";
    }

    std::cout << std::string(totalWidth, '-') << std::endl;
}