#pragma once

#include <iostream>
#include <string>
#include <cctype>

#include "structures.hpp"
#include "array.hpp"

// Ф3. Пошук за частиною назви

inline std::string searchToLower(const std::string &s){
    std::string r = s;
    for(std::size_t i = 0; i < r.size(); i++){
        r[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(r[i])));
    }
    return r;
}

// виводить знайдені товари, повертає їх кількість
inline int searchProducts(const Inventory &inv, const std::string &query){
    std::string q = searchToLower(query);
    int found = 0;
    for(int i = 0; i < inv.size; i++){
        if(searchToLower(inv.items[i].name).find(q) != std::string::npos){
            std::cout << inv.items[i] << "\n";
            found++;
        }
    }
    return found;
}

// пункт меню "Пошук"
inline void menuSearch(const Inventory &inv){
    std::cout << "Введіть частину назви: ";
    std::string query;
    std::getline(std::cin, query);
    if(query.empty()){
        std::cout << "Помилка: запит порожній.\n";
        return;
    }
    if(searchProducts(inv, query) == 0){
        std::cout << "Нічого не знайдено.\n";
    }
}