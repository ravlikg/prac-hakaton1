#pragma once

#include <iostream>
#include <string>

#include "structures.hpp"
#include "array.hpp"
#include "input.hpp"

// Ф3. Пошук за частиною назви (регістр не важливий)

// виводить знайдені товари, повертає їх кількість
inline int searchProducts(const Inventory &inv, const std::string &query){
    std::string q = lower(query);
    int found = 0;
    for(int i = 0; i < inv.size; i++){
        if(lower(inv.items[i].name).find(q) != std::string::npos){
            std::cout << inv.items[i] << "\n";
            found++;
        }
    }
    return found;
}

// пункт меню "Пошук"
inline void menuSearch(const Inventory &inv){
    std::string query = ReadName("Введіть частину назви: ");
    if(searchProducts(inv, query) == 0){
        std::cout << "Нічого не знайдено.\n";
    }
}