#pragma once

#include <iostream>
#include <climits>
#include <string>

#include "structures.hpp"
#include "array.hpp"
#include "input.hpp"

// Ф5. Поповнити склад
inline void handleRestock(Inventory &inv) {
    if (inv.size == 0) {
        std::cout << "Склад порожній: поповнювати нічого." << std::endl;
        return;
    }

    std::string name = ReadName("Введіть назву товару: ");
    int index = findProduct(inv, name);
    if (index == -1) {
        std::cout << "Помилка: товару з такою назвою немає на складі." << std::endl;
        return;
    }

    int amount = ReadQuantity("Введіть, на скільки збільшити кількість: ");
    if (inv.items[index].quantity > INT_MAX - amount) {
        std::cout << "Помилка: кількість товару стане завеликою." << std::endl;
        return;
    }

    inv.items[index].quantity += amount;
    std::cout << "Склад поповнено на " << amount << " шт. Тепер: "
              << inv.items[index] << std::endl;
}