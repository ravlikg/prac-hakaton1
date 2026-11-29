#pragma once

#include <iostream>
#include <iomanip>

#include "structures.hpp"
#include "array.hpp"

// Ф8. Звіт

// загальна вартість складу (ціна * кількість) - РЕКУРСІЄЮ
inline double totalValueRec(const Inventory &inv, int index){
    if(index >= inv.size){
        return 0.0; // порожній склад дає 0.00
    }
    return inv.items[index].price * inv.items[index].quantity
           + totalValueRec(inv, index + 1);
}

// пункт меню "Звіт"
inline void menuReport(const Inventory &inv){
    std::cout << "=== Звіт ===\n";
    std::cout << "Загальна вартість складу: " << std::fixed
              << std::setprecision(2) << totalValueRec(inv, 0) << " грн\n";

    std::cout << "Товари, яких менше 5 шт.:\n";
    int count = 0;
    for(int i = 0; i < inv.size; i++){
        if(inv.items[i].quantity < 5){
            std::cout << "  " << inv.items[i] << "\n";
            count++;
        }
    }
    if(count == 0){
        std::cout << "  Немає.\n";
    }
}