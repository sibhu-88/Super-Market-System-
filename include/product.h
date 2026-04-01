#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

struct Product {
    int id;
    std::string name;
    double price;
    int quantity;
};

struct BillItem {
    std::string name;
    double price;
    int qty;
    double subtotal;
};

#endif // PRODUCT_H