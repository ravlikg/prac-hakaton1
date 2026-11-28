#pragma once

#include <iostream>
#include <string>

// запис про один продаж
struct Sale {
    std::string productName;
    int quantity = 0;
    double price = 0.0;
};

// вузол зв'язного списку
struct SaleNode {
    Sale data;
    SaleNode* next = nullptr;
};

// стек продажів: top вказує на останній продаж
struct SalesStack {
    SaleNode* top = nullptr;
};

inline void initStack(SalesStack &st){
    st.top = nullptr;
}

inline bool isStackEmpty(const SalesStack &st){
    return st.top == nullptr;
}

// покласти продаж на вершину
inline void pushSale(SalesStack &st, const Sale &s){
    SaleNode* node = new SaleNode;
    node->data = s;
    node->next = st.top;
    st.top = node;
}

// дістати останній продаж; false, якщо стек порожній
inline bool popSale(SalesStack &st, Sale &out){
    if(isStackEmpty(st)){
        return false;
    }
    SaleNode* old = st.top;
    out = old->data;
    st.top = old->next;
    delete old;
    return true;
}

// звільнити всі вузли (викликати при виході з програми)
inline void freeStack(SalesStack &st){
    Sale tmp;
    while(popSale(st, tmp)){
    }
}