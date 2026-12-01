#pragma once

#include <iostream>
#include <iomanip>
#include <string>

#include "structures.hpp"
#include "array.hpp"
#include "stack.hpp"
#include "input.hpp"

// Ф4. Продаж
// У історію кладемо назву, кількість і ціну ЗА ОДИНИЦЮ на момент продажу.

// true, якщо продаж відбувся; total - сума продажу
inline bool sellProduct(Inventory &inv, SalesStack &history, const std::string &name, int qty, double &total){
    total = 0.0;
    int idx = findProduct(inv, name);
    if(idx < 0){
        std::cout << "Відмова: товар \"" << name << "\" не знайдено.\n";
        return false;
    }
    if(qty <= 0){
        std::cout << "Відмова: кількість має бути більше нуля.\n";
        return false;
    }
    Product &p = inv.items[idx];
    if(p.quantity < qty){
        std::cout << "Відмова: на складі лише " << p.quantity
                  << " шт., а потрібно " << qty << ".\n";
        return false;
    }

    p.quantity -= qty;
    total = p.price * qty;

    Sale s;
    s.productName = p.name;
    s.quantity = qty;
    s.price = p.price;
    pushSale(history, s);
    return true;
}

// пункт меню "Продаж"
inline void menuSell(Inventory &inv, SalesStack &history){
    if(inv.size == 0){
        std::cout << "Склад порожній: продавати нічого.\n";
        return;
    }
    std::string name = ReadName("Назва товару: ");
    if(findProduct(inv, name) < 0){
        std::cout << "Відмова: товар \"" << name << "\" не знайдено.\n";
        return;
    }
    int qty = ReadQuantity("Кількість: ");
    double total = 0.0;
    if(sellProduct(inv, history, name, qty, total)){
        std::cout << "Продано: " << name << " x" << qty
                  << ". Сума: " << std::fixed << std::setprecision(2)
                  << total << " грн\n";
    }
}