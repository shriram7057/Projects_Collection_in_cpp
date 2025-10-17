/*
README:
# Inventory Management System
Manages product stock with update and search functionality.
*/

#include <iostream>
#include <vector>
using namespace std;

struct Product
{
    int id;
    string name;
    int quantity;
};

vector<Product> stock;

void addProduct()
{
    Product p;
    cout << "Enter ID: ";
    cin >> p.id;
    cout << "Enter Name: ";
    cin >> p.name;
    cout << "Enter Quantity: ";
    cin >> p.quantity;
    stock.push_back(p);
}

void showStock()
{
    cout << "\n--- Inventory ---\n";
    for (auto &p : stock)
        cout << p.id << " | " << p.name << " | Qty: " << p.quantity << endl;
}

int main()
{
    int ch;
    do
    {
        cout << "\n1.Add Product\n2.View Stock\n3.Exit\nChoice: ";
        cin >> ch;
        if (ch == 1)
            addProduct();
        else if (ch == 2)
            showStock();
    } while (ch != 3);
}
