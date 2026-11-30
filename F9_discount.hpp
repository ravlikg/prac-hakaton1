#pragma once

#include <iostream>
#include <iomanip>
#include <cmath>
#include "structures.hpp"
#include "array.hpp"
#include "input.hpp"

// Ф9: Знизити ціну всіх товарів категорії на X% (X від 1 до 90)
inline void handleDiscountByCategory(Inventory& inv) {
    if (inv.size == 0) {
        std::cout << "Склад порожній. Немає товарів для знижки." << std::endl;
        return;
    }

    Category targetCat = ReadCategory("Оберіть категорію для знижки:");
    int percent = ReadPercent("Введіть відсоток знижки (1-90): ");

    double factor = 1.0 - (static_cast<double>(percent) / 100.0);
    int updatedCount = 0;

    for (int i = 0; i < inv.size; ++i) {
        if (inv.items[i].category == targetCat) {
            double discounted = std::round(inv.items[i].price * factor * 100.0) / 100.0;
            if (discounted < 0.01) {
                discounted = 0.01;
            }
            inv.items[i].price = discounted;
            ++updatedCount;
        }
    }

    if (updatedCount == 0) {
        std::cout << "Товарів категорії " << categoryToString(targetCat)
                  << " на складі не знайдено." << std::endl;
    } else {
        std::cout << "Знижку " << percent << "% застосовано до " << updatedCount
                  << " товар(ів) категорії " << categoryToString(targetCat) << "." << std::endl;
    }
}