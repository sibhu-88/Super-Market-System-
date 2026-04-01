#include "inventory.h"
#include "billing.h"
#include <iostream>

using namespace std;

void adminMenu() {
    int choice;
    do {
        cout << "\n=== ADMIN MENU ===\n"
                  << "1. Add product\n"
                  << "2. View inventory\n"
                  << "3. Update product\n"
                  << "4. Delete product\n"
                  << "5. Search product\n"
                  << "6. Back\n"
                  << "→ ";
        cin >> choice;

        switch (choice) {
            case 1: addProduct();     break;
            case 2: viewInventory();  break;
            case 3: updateProduct();  break;
            case 4: deleteProduct();  break;
            case 5: searchProduct();  break;
            case 6: return;
            default: cout << "Invalid.\n";
        }
    } while (true);
}

int main() {
    loadInventory();

    int choice;
    do {
        cout << "\n=== SUPERMARKET SYSTEM ===\n"
                  << "1. Admin (Manage Inventory)\n"
                  << "2. Billing\n"
                  << "3. Exit\n"
                  << "→ ";
        cin >> choice;

        switch (choice) {
            case 1: adminMenu();      break;
            case 2: generateBill();   break;
            case 3: 
                saveInventory();
                cout << "Data saved. Goodbye.\n";
                break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 3);

    return 0;
}