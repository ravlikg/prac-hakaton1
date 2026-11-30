#pragma once

#include <iostream>
#include <iomanip>
#include <string>

#include "structures.hpp"
#include "array.hpp"
#include "input.hpp"

// Ф6. Змінити ціну
inline void handleChangePrice(Inventory &inv) {
    if (inv.size == 0) {
        std::cout << "Склад порожній: неможливо змінити ціну." << std::endl;
        return;
    }

    std::string name = ReadName("Введіть назву товару: ");
    int index = findProduct(inv, name);
    if (index == -1) {
        std::cout << "Помилка: товару з такою назвою немає на складі." << std::endl;
        return;
    }

    double newPrice = ReadPrice("Введіть нову ціну товару: ");
    double oldPrice = inv.items[index].price;

    inv.items[index].price = newPrice;
    std::cout << "Ціну змінено: " << std::fixed << std::setprecision(2)
              << oldPrice << " -> " << newPrice << " грн. Тепер: "
              << inv.items[index] << std::endl;
}