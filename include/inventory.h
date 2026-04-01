#ifndef INVENTORY_H
#define INVENTORY_H

#include "product.h"
#include <vector>
#include <string>

extern std::vector<Product> inventory;

void loadInventory();
void saveInventory();

void addProduct();
void viewInventory();
void updateProduct();
void deleteProduct();
void searchProduct();

#endif // INVENTORY_H