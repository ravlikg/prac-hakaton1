#pragma once

#include <iostream>
#include <string>
#include "structures.hpp"
#include "array.hpp"
#include "input.hpp"

inline void handleDeleteProduct(Inventory &inv){
    if(inv.size == 0){
        std::cout << "Склад порожній, немає що видаляти.\n";
        return;
    }

    std::string name = ReadName("Введіть назву товару для видалення: ");
    int idx = findProduct(inv, name);
    if(idx == -1){
        std::cout << "Товар \"" << name << "\" не знайдено на складі.\n";
        return;
    }

    Product removed = inv.items[idx];
    removeProduct(inv, idx);

    std::cout << "Видалено: " << removed << "\n";
}