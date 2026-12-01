#include <iostream>
#include "input.hpp"
#include "F1_add_product.hpp"
#include "F2_show_table.hpp"
#include "F3_search.hpp"
#include "F4_sell.hpp"
#include "F8_report.hpp"
#include "F9_discount.hpp"
#include "F5_restock.hpp"
#include "F6_change_price.hpp"
#include "array.hpp"
#include "stack.hpp"
#include "F10_cancel_sale.hpp"
#include "F7_delete_product.hpp"
void PrintMenu();
int main(void){
    bool running = true;
    Inventory inv;
    initInventory(inv);
    SalesStack history;
    initStack(history);
    std::cout << "Вітаємо у нашому Mini Shop Manager\n";

    try {
        while(running){
            PrintMenu();
            int choice = ReadInt("Ваш вибір: ", 0,10);
            switch (choice)
            {
            case 1:
                handleAddProduct(inv);
                break;
            case 2:
                handleShowTable(inv);
                break;
            case 3:
                menuSearch(inv);
                break;
            case 4:
                menuSell(inv,history);
                break;
            case 5:
                handleRestock(inv);
                break;
            case 6:
                handleChangePrice(inv);
                break;
            case 7:
                handleDeleteProduct(inv);
                break;
            case 8:
                menuReport(inv);
                break;
            case 9:
                handleDiscountByCategory(inv);
                break;
            case 10:
                handleCancelSale(inv, history);
                break;
            case 0:
                running = false;
                break;
            default:
                std::cout << "Помилка: Ви ввели невірний пункт меню. Пункта " << choice << " не існує, спробуйте ще раз!" << std::endl;
                break;
            }

        }
    } catch (const EofExit&) {
    }
    freeStack(history);
    freeInventory(inv);

    return 0;
}
void PrintMenu(){
    std::cout << "\n===== Mini Shop Manager =====\n";
    std::cout << "1. Додати товар\n";
    std::cout << "2. Таблиця товарів\n";
    std::cout << "3. Пошук\n";
    std::cout << "4. Продаж\n";
    std::cout << "5. Поповнити склад\n";
    std::cout << "6. Змінити ціну\n";
    std::cout << "7. Видалити товар\n";
    std::cout << "8. Звіт\n";
    std::cout << "9. Знижка на категорію\n";
    std::cout << "10. Скасування продажу\n";
    std::cout << "0. Вихід\n";
}