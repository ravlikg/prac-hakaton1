#pragma once

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include "structures.hpp"
#include "array.hpp"
#include "input.hpp"

inline void printPadLeft(const std::string& text, int width) {
    size_t len = utf8Length(text);
    int pad = (static_cast<size_t>(width) > len) ? (width - static_cast<int>(len)) : 0;
    std::cout << text << std::string(pad, ' ');
}

inline void printPadRight(const std::string& text, int width) {
    size_t len = utf8Length(text);
    int pad = (static_cast<size_t>(width) > len) ? (width - static_cast<int>(len)) : 0;
    std::cout << std::string(pad, ' ') << text;
}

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
    printPadLeft("№", wNum);
    printPadLeft("Назва", wName);
    printPadLeft("Категорія", wCat);
    printPadRight("Ціна (грн)", wPrice);
    printPadRight("К-сть", wQty);
    std::cout << "\n" << std::string(totalWidth, '-') << "\n";

    for (int i = 0; i < inv.size; ++i) {
        std::string displayName = inv.items[i].name;
        if (utf8Length(displayName) >= static_cast<size_t>(wName)) {
            displayName = utf8Truncate(displayName, wName - 4) + "...";
        }

        std::ostringstream priceOut;
        priceOut << std::fixed << std::setprecision(2) << inv.items[i].price;

        printPadLeft(std::to_string(i + 1), wNum);
        printPadLeft(displayName, wName);
        printPadLeft(categoryToString(inv.items[i].category), wCat);
        printPadRight(priceOut.str(), wPrice);
        printPadRight(std::to_string(inv.items[i].quantity), wQty);
        std::cout << "\n";
    }

    std::cout << std::string(totalWidth, '-') << std::endl;
}