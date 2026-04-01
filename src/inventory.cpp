#include "inventory.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

vector<Product> inventory;

void loadInventory() {
    inventory.clear();
    ifstream file("../data/inventory.txt");
    if (!file.is_open()) {
        cout << "No inventory file found. Starting empty.\n";
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos) continue;

        Product p;
        p.id       = stoi(line.substr(0, p1));
        p.name     = line.substr(p1 + 1, p2 - p1 - 1);
        p.price    = stod(line.substr(p2 + 1, p3 - p2 - 1));
        p.quantity = stoi(line.substr(p3 + 1));

        inventory.push_back(p);
    }
    file.close();
}

void saveInventory() {
    ofstream file("../data/inventory.txt");
    for (const auto& p : inventory) {
        file << p.id << "|" << p.name << "|" << p.price << "|" << p.quantity << "\n";
    }
    file.close();
}

void addProduct() {
    Product p;
    cout << "\n=== Add New Product ===\n";
    cout << "Enter Product ID: ";
    cin >> p.id;

    // Check duplicate ID
    for (const auto& prod : inventory) {
        if (prod.id == p.id) {
            cout << "Error: ID already exists!\n";
            return;
        }
    }

    cin.ignore(); // clear newline
    cout << "Enter Product Name: ";
    getline(cin, p.name);

    cout << "Enter Price (₹): ";
    cin >> p.price;
    cout << "Enter Quantity: ";
    cin >> p.quantity;

    inventory.push_back(p);
    cout << "Product added successfully!\n";
    saveInventory();
}

void viewInventory() {
    if (inventory.empty()) {
        cout << "Inventory is empty!\n";
        return;
    }

    cout << "\n=== Current Inventory ===\n";
    cout << left
         << setw(6)  << "ID"
         << setw(25) << "Product Name"
         << setw(12) << "Price (₹)"
         << setw(10) << "Stock" << endl;
    cout << string(60, '-') << endl;

    for (const auto& p : inventory) {
        cout << left
             << setw(6)  << p.id
             << setw(25) << p.name
             << setw(12) << fixed << setprecision(2) << p.price
             << setw(10) << p.quantity << endl;
    }
}

void updateProduct() {
    int id;
    cout << "\nEnter Product ID to update: ";
    cin >> id;

    auto it = find_if(inventory.begin(), inventory.end(),
                      [id](const Product& p){ return p.id == id; });

    if (it == inventory.end()) {
        cout << "Product not found!\n";
        return;
    }

    int choice;
    cout << "What do you want to update?\n";
    cout << "1. Name\n2. Price\n3. Quantity\nChoice: ";
    cin >> choice;

    if (choice == 1) {
        cin.ignore();
        cout << "New Name: ";
        getline(cin, it->name);
    } else if (choice == 2) {
        cout << "New Price: ";
        cin >> it->price;
    } else if (choice == 3) {
        cout << "New Quantity: ";
        cin >> it->quantity;
    } else {
        cout << "Invalid choice!\n";
        return;
    }
    cout << "Updated successfully!\n";
    saveInventory();
}

void deleteProduct() {
    int id;
    cout << "\nEnter Product ID to delete: ";
    cin >> id;

    auto it = find_if(inventory.begin(), inventory.end(),
                      [id](const Product& p){ return p.id == id; });

    if (it == inventory.end()) {
        cout << "Product not found!\n";
        return;
    }

    inventory.erase(it);
    cout << "Product deleted!\n";
    saveInventory();
}

void searchProduct() {
    int id;
    cout << "\nEnter Product ID to search: ";
    cin >> id;

    auto it = find_if(inventory.begin(), inventory.end(),
                      [id](const Product& p){ return p.id == id; });

    if (it == inventory.end()) {
        cout << "Product not found!\n";
        return;
    }

    cout << "\nProduct Found:\n";
    cout << "ID       : " << it->id << endl;
    cout << "Name     : " << it->name << endl;
    cout << "Price    : ₹" << fixed << setprecision(2) << it->price << endl;
    cout << "Stock    : " << it->quantity << endl;
}