#pragma once

#include <iostream>
#include <string>
#include "structures.hpp"
#include "array.hpp"
#include "input.hpp"

// додати товар на склад
inline void handleAddProduct(Inventory& inv) {
    std::string name = ReadName("Введіть назву товару: ");

    // перевірка чи є вже товар з такою назвою
    if (findProduct(inv, name) != -1) {
        std::cout << "Помилка: товар із такою назвою вже існує на складі." << std::endl;
        return;
    }

    double price = ReadPrice("Введіть ціну товару: ");
    int quantity = ReadQuantity("Введіть кількість товару: ");
    Category category = ReadCategory("Оберіть категорію:");

    Product newProduct{name, price, quantity, category};
    addProduct(inv, newProduct);

    std::cout << "Товар успішно додано: " << newProduct << std::endl;
}