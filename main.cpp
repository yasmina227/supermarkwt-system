#include <iostream>
#include <string>
#include <vector>
#include <limits>

using namespace std;

// ----------------- Parent Class -----------------
class Products {
protected:
    string Name, ID;
    double Price;
    int Quantity, ExpiryYear;
    static int TotalProducts;

public:
    Products(string name, string id, double price, int quantity, int expiryYear)
        : Name(name), ID(id), Price(price), Quantity(quantity), ExpiryYear(expiryYear) {
        TotalProducts++;
    }

    virtual ~Products() {
        if (TotalProducts > 0)
            TotalProducts--;
    }

    string getName() const { return Name; }
    string getID() const { return ID; }
    double getPrice() const { return Price; }
    int getQuantity() const { return Quantity; }
    int getExpiryYear() const { return ExpiryYear; }

    void setQuantity(int quantity) { Quantity = quantity; }

    // Operator overloading to check ID
    bool operator==(const string& searchId) const {
        return this->ID == searchId;
    }

    static int getTotal() { return TotalProducts; }
};

int Products::TotalProducts = 0;

// ----------------- Customer Manager (inherits Products) -----------------
class CustomerManager : public Products {
public:
    CustomerManager(string n, string i, double p, int q, int ey)
        : Products(n, i, p, q, ey) {}

    bool processSale(int reqQty, int currentYear) {
        if (currentYear > ExpiryYear) {
            cout << "\n>>> ALERT: Product [" << Name << "] is EXPIRED! Remove it immediately.\n";
            return false;
        }
        if (Quantity < reqQty) {
            cout << "\n>>> ALERT: Product [" << Name << "] is OUT OF STOCK! Restock needed.\n";
            return false;
        }
        Quantity -= reqQty;
        return true;
    }

    void printBill(int reqQty) {
        cout << "\n========================";
        cout << "\n      CUSTOMER BILL     ";
        cout << "\n========================";
        cout << "\nItem: " << Name;
        cout << "\nQuantity: " << reqQty;
        cout << "\nTotal Price: $" << Price * reqQty;
        cout << "\n========================\n";
    }
};

// ----------------- Admin Manager (inherits Products) -----------------
class AdminManager : public Products {
public:
    AdminManager(string n, string i, double p, int q, int ey)
        : Products(n, i, p, q, ey) {}

    void restock(int amount) {
        Quantity += amount;
        cout << "\nAdmin: Stock updated for " << Name << ". New quantity: " << Quantity << endl;
    }

    void displayAdminView() {
        cout << "ID: " << ID
             << " | Name: " << Name
             << " | Stock: " << Quantity
             << " | Expiry: " << ExpiryYear << endl;
    }
};

// ----------------- Main -----------------
int main() {
    vector<CustomerManager> inventory;
    int choice;
    int currentYear = 2025;

    while (true) {
        cout << "\n--- Supermarket Management System ---";
        cout << "\n1. Add New Product (Admin)";
        cout << "\n2. Remove Product (Admin)";
        cout << "\n3. Restock Product (Admin)";
        cout << "\n4. Buy Product (Customer)";
        cout << "\n5. Show All Products";
        cout << "\n6. Exit";
        cout << "\nEnter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore();

        if (choice == 1) { // Add Product
            string n, id; double p; int q, ey;
            cout << "Enter Name: "; getline(cin, n);
            cout << "Enter ID: "; getline(cin, id);
            cout << "Enter Price: "; cin >> p;
            cout << "Enter Quantity: "; cin >> q;
            cout << "Enter Expiry Year: "; cin >> ey;
            cin.ignore();
            inventory.push_back(CustomerManager(n, id, p, q, ey));
            cout << "Product added successfully!\n";
            } else if (choice == 2) { // Remove Product
            string searchId;
            cout << "Enter ID to remove: "; getline(cin, searchId);
            bool found = false;
            for (auto it = inventory.begin(); it != inventory.end(); ++it) {
                if (*it == searchId) {
                    inventory.erase(it);
                    cout << "Product removed.\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Product not found!\n";

        } else if (choice == 3) { // Restock
            string searchId; int extra;
            cout << "Enter ID to restock: "; getline(cin, searchId);
            bool found = false;
            for (auto& prod : inventory) {
                if (prod == searchId) {
                    cout << "Enter additional quantity: "; cin >> extra;
                    cin.ignore();
                    AdminManager temp(prod.getName(), prod.getID(), prod.getPrice(), prod.getQuantity(), prod.getExpiryYear());
                    temp.restock(extra);
                    prod.setQuantity(temp.getQuantity());
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Product not found!\n";

        } else if (choice == 4) { // Buy
            string searchId; int buyQty;
            cout << "Enter Product ID: "; getline(cin, searchId);
            bool found = false;
            for (auto& prod : inventory) {
                if (prod == searchId) {
                    found = true;
                    cout << "Enter Quantity to buy: "; cin >> buyQty;
                    cin.ignore();
                    if (prod.processSale(buyQty, currentYear)) {
                        prod.printBill(buyQty);
                    }
                    break;
                }
            }
            if (!found) cout << "Product not found!\n";

        } else if (choice == 5) { // Show All
            cout << "\n--- Inventory List ---\n";
            for (auto& prod : inventory) {
                AdminManager temp(prod.getName(), prod.getID(), prod.getPrice(), prod.getQuantity(), prod.getExpiryYear());
                temp.displayAdminView();
            }
            cout << "Total unique products: " << Products::getTotal() << endl;

        } else if (choice == 6) { // Exit
            break;

        } else {
            cout << "Invalid choice, try again.\n";
        }
    }

    return 0;
}