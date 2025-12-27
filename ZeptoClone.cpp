#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>

using namespace std;

/* ================= PRODUCT ================= */

class Product {
    int sku;
    string name;
    double price;

public:
    Product(int s, string n, double p) : sku(s), name(n), price(p) {}
    int getSku() { return sku; }
    string getName() { return name; }
    double getPrice() { return price; }
};

class ProductFactory {
public:
    static Product* createProduct(int sku) {
        if (sku == 101) return new Product(101, "Apple", 20);
        if (sku == 102) return new Product(102, "Banana", 10);
        if (sku == 103) return new Product(103, "Chocolate", 50);
        if (sku == 201) return new Product(201, "T-Shirt", 500);
        return new Product(sku, "Item" + to_string(sku), 100);
    }
};

/* ================= INVENTORY ================= */

class Inventory {
    map<int,int> stock;

public:
    void addStock(int sku, int qty) {
        stock[sku] += qty;
    }

    int checkStock(int sku) {
        return stock.count(sku) ? stock[sku] : 0;
    }

    int takeStock(int sku, int qty) {
        int available = checkStock(sku);
        int taken = min(available, qty);
        stock[sku] -= taken;
        return taken;
    }

    map<int,int> getStock() { return stock; }
};

/* ================= DARK STORE ================= */

class DarkStore {
    string name;
    double x, y;
    Inventory inventory;

public:
    DarkStore(string n, double xx, double yy) : name(n), x(xx), y(yy) {}

    string getName() { return name; }

    double distanceTo(double ux, double uy) {
        return sqrt((x-ux)*(x-ux) + (y-uy)*(y-uy));
    }

    void addStock(int sku, int qty) {
        inventory.addStock(sku, qty);
        cout << "[Inventory] " << name << " added SKU "
             << sku << " x" << qty << endl;
    }

    int checkStock(int sku) {
        return inventory.checkStock(sku);
    }

    int takeStock(int sku, int qty) {
        return inventory.takeStock(sku, qty);
    }
};

/* ================= DARK STORE MANAGER ================= */

class DarkStoreManager {
    vector<DarkStore*> stores;
    static DarkStoreManager* instance;

    DarkStoreManager() {}

public:
    static DarkStoreManager* getInstance() {
        if (!instance) instance = new DarkStoreManager();
        return instance;
    }

    void registerStore(DarkStore* ds) {
        stores.push_back(ds);
    }

    vector<DarkStore*> getNearby(double x, double y, double maxDist) {
        vector<pair<double, DarkStore*>> temp;
        for (auto s : stores) {
            double d = s->distanceTo(x, y);
            if (d <= maxDist)
                temp.push_back(make_pair(d, s));
        }
        sort(temp.begin(), temp.end());
        vector<DarkStore*> res;
        for (auto &p : temp) res.push_back(p.second);
        return res;
    }

    ~DarkStoreManager() {
        for (auto s : stores) delete s;
    }
};

DarkStoreManager* DarkStoreManager::instance = nullptr;

/* ================= CART ================= */

class Cart {
public:
    vector<pair<Product*, int>> items;

    void addItem(int sku, int qty) {
        Product* p = ProductFactory::createProduct(sku);
        items.push_back(make_pair(p, qty));
        cout << "[Cart] Added " << p->getName()
             << " (SKU " << sku << ") x" << qty << endl;
    }

    vector<pair<Product*, int>> getItems() {
        return items;
    }

    double getTotal() {
        double sum = 0;
        for (auto &it : items)
            sum += it.first->getPrice() * it.second;
        return sum;
    }

    ~Cart() {
        for (auto &it : items) delete it.first;
    }
};

/* ================= USER ================= */

class User {
public:
    string name;
    double x, y;
    Cart* cart;

    User(string n, double xx, double yy) : name(n), x(xx), y(yy) {
        cart = new Cart();
        cout << "\n[User] " << name << " entered platform at ("
             << x << "," << y << ")\n";
    }

    ~User() { delete cart; }
};

/* ================= ORDER MANAGER ================= */

class OrderManager {
public:
    static void placeOrder(User* user) {

        cout << "\n========== PLACING ORDER ==========\n";
        cout << "Customer: " << user->name << endl;

        auto stores =
            DarkStoreManager::getInstance()->getNearby(user->x, user->y, 5.0);

        if (stores.empty()) {
            cout << "No stores nearby\n";
            return;
        }

        cout << "\nNearby Dark Stores:\n";
        for (auto s : stores)
            cout << " - " << s->getName() << endl;

        map<int,int> needed;
        for (auto &it : user->cart->getItems())
            needed[it.first->getSku()] += it.second;

        int partner = 1;

        for (auto store : stores) {
            cout << "\nChecking inventory at " << store->getName() << endl;

            vector<int> eraseList;

            for (auto it = needed.begin(); it != needed.end(); ++it) {
                int sku = it->first;
                int qty = it->second;

                int taken = store->takeStock(sku, qty);
                if (taken > 0) {
                    cout << "  " << store->getName()
                         << " supplies SKU " << sku
                         << " x" << taken
                         << " | Assigned Partner" << partner << endl;

                    it->second -= taken;
                    if (it->second == 0)
                        eraseList.push_back(sku);
                }
            }

            for (int s : eraseList) needed.erase(s);
            if (!eraseList.empty()) partner++;

            if (needed.empty()) break;
        }

        cout << "\n========== ORDER SUMMARY ==========\n";
        cout << "User: " << user->name << endl;

        if (!needed.empty()) {
            cout << "Unfulfilled Items:\n";
            for (auto it = needed.begin(); it != needed.end(); ++it)
                cout << " SKU " << it->first << " x" << it->second << endl;
        } else {
            cout << "Order fulfilled successfully\n";
        }

        cout << "Total Bill: Rs" << user->cart->getTotal() << endl;
        cout << "==================================\n";
    }
};

/* ================= MAIN ================= */

int main() {

    DarkStore* A = new DarkStore("DarkStore-A", 0, 0);
    DarkStore* B = new DarkStore("DarkStore-B", 4, 1);
    DarkStore* C = new DarkStore("DarkStore-C", 2, 3);

    A->addStock(101, 5);
    A->addStock(102, 2);

    B->addStock(101, 3);
    B->addStock(103, 10);

    C->addStock(102, 5);
    C->addStock(201, 7);

    auto mgr = DarkStoreManager::getInstance();
    mgr->registerStore(A);
    mgr->registerStore(B);
    mgr->registerStore(C);

    User* user = new User("Naksh", 1, 1);

    cout << "\n[Cart Actions]\n";
    user->cart->addItem(101, 4);
    user->cart->addItem(102, 3);
    user->cart->addItem(103, 2);

    OrderManager::placeOrder(user);

    delete user;
    delete mgr;

    return 0;
}
