#pragma once

#include <iostream>
#include <iomanip>
#include <climits>
#include "structures.hpp"
#include "array.hpp"
#include "stack.hpp"

// Ф10. Скасування останнього продажу

// дістає останній продаж зі стека і повертає товар на склад
inline void handleCancelSale(Inventory &inv, SalesStack &history){
    Sale s;
    if(!popSale(history, s)){
        std::cout << "Немає продажів для скасування.\n";
        return;
    }

    int idx = findProduct(inv, s.productName);
    if(idx == -1){
        // товар могли видалити через Ф7 - повертати нікуди
        std::cout << "Продаж видалено з історії, але товару \"" << s.productName
                  << "\" вже немає на складі, кількість не повернуто.\n";
        return;
    }

    if(inv.items[idx].quantity > INT_MAX - s.quantity){
        std::cout << "Помилка: кількість товару на складі перевищить максимум.\n";
        return;
    }

    inv.items[idx].quantity += s.quantity;
    std::cout << "Скасовано продаж: " << s.productName << ", "
              << s.quantity << " шт. на суму " << std::fixed << std::setprecision(2)
              << s.quantity * s.price << " грн.\n"
              << "Тепер на складі: " << inv.items[idx].quantity << " шт.\n";
}