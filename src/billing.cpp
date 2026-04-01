#include "billing.h"
#include "inventory.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

void generateBill()
{
    if (inventory.empty())
    {
        cout << "No products available!\n";
        return;
    }

    vector<BillItem> bill;
    double grandTotal = 0.0;
    char addMore;

    cout << "\n=== NEW BILL ===\n";

    do
    {
        addMore = 'n';
        int id, qty;
        cout << "Product ID: ";
        cin >> id;

        auto it = find_if(inventory.begin(), inventory.end(),
                               [id](const Product &p)
                               { return p.id == id; });

        if (it == inventory.end())
        {
            cout << "Not found.\n";
            continue;
        }

        cout << "Stock: " << it->quantity << " | Price: ₹" << it->price << "\n";
        cout << "Quantity: ";
        cin >> qty;

        if (qty <= 0 || qty > it->quantity)
        {
            cout << "Invalid quantity!\n";
            continue;
        }

        double subtotal = it->price * qty;
        bill.push_back({it->name, it->price, qty, subtotal});
        grandTotal += subtotal;

        it->quantity -= qty;

        cout << "Add more? (y/n): ";
        cin >> addMore;
    } while (addMore == 'y' || addMore == 'Y');

    // Print beautiful bill
    cout << "\n"
         << string(60, '=') << endl;
    cout << setw(40) << "SUPERMARKET BILL" << endl;
    cout << string(60, '=') << endl;

    cout << left
         << setw(25) << "Item"
         << setw(10) << "Price"
         << setw(8) << "Qty"
         << setw(12) << "Amount" << endl;
    cout << string(60, '-') << endl;

    for (const auto &item : bill)
    {
        cout << left
             << setw(25) << item.name
             << setw(10) << fixed << setprecision(2) << item.price
             << setw(8) << item.qty
             << setw(12) << item.subtotal << endl;
    }

    cout << string(60, '-') << endl;
    cout << right << setw(43) << "Grand Total : ₹"
         << fixed << setprecision(2) << grandTotal << endl;

    // Optional: Add 18% GST
    double gst = grandTotal * 0.18;
    cout << right << setw(43) << "GST (18%)   : ₹" << gst << endl;
    cout << right << setw(43) << "Final Total : ₹" << (grandTotal + gst) << endl;
    cout << string(60, '=') << endl;

    saveInventory(); // Save reduced stock
    cout << "Thank you for shopping!\n";

    saveInventory();
    cout << "Thank you!\n";
}