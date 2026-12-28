#include <iostream>
#include <iomanip>
#include <stack>
#include <queue>
#include <vector>
#include <string>
using namespace std;

string itemNames[] = {"Idli", "Dosa", "Biryani", "Parotta", "Tea"};
int itemPrices[] = {30, 50, 150, 40, 15};
const int N = 5;

struct Order {
    int custId;
    string name;
    string items;
    int total;
    bool vip;
    string status;   // Waiting in queue / Out for delivery / Delivered
};

vector<Order> allOrders;   // record of every order, used for tracking
int nextCustId = 101;

// Priority queue: VIP orders first, then first come first served
struct Compare {
    bool operator()(int a, int b) {
        if (allOrders[a].vip != allOrders[b].vip)
            return allOrders[a].vip < allOrders[b].vip;
        return a > b;
    }
};
priority_queue<int, vector<int>, Compare> orderQueue;

void header() {
    cout << "\n============================================\n";
    cout << "            FOOD ORDER SYSTEM\n";
    cout << "============================================\n";
}

int readInt() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number: ";
    }
    cin.ignore(1000, '\n');
    return x;
}

void showMenu() {
    cout << "\n------------- MENU -------------\n";
    for (int i = 0; i < N; i++)
        cout << i + 1 << ". " << left << setw(10) << itemNames[i]
             << "Rs " << itemPrices[i] << endl;
}

void summary() {
    int w = 0, o = 0, d = 0;
    for (auto &x : allOrders) {
        if (x.status == "Waiting in queue") w++;
        else if (x.status == "Out for delivery") o++;
        else d++;
    }
    cout << "Waiting: " << w << " | Out for delivery: " << o
         << " | Delivered: " << d << endl;
}

int findOrder(int id) {
    for (int i = 0; i < (int)allOrders.size(); i++)
        if (allOrders[i].custId == id) return i;
    return -1;
}

void showCart(stack<int> cart) {   // copy, so the real cart is unchanged
    if (cart.empty()) { cout << "Cart is empty\n"; return; }
    int total = 0;
    cout << "\nItems in cart (latest first):\n";
    while (!cart.empty()) {
        int i = cart.top(); cart.pop();
        cout << " - " << itemNames[i] << "  Rs " << itemPrices[i] << endl;
        total += itemPrices[i];
    }
    cout << "Total: Rs " << total << endl;
}

void newCustomerOrder() {
    cout << "\nEnter customer name: ";
    string name;
    getline(cin, name);
    if (name.empty()) { cout << "Name cannot be empty.\n"; return; }

    int id = nextCustId++;
    cout << "Welcome, " << name << "! Your Customer ID is " << id << endl;

    stack<int> cart;   // STACK: items of this customer
    showMenu();

    while (true) {
        cout << "\n--- Cart of " << name << " (ID " << id << ") ---\n";
        cout << "1.Show menu 2.Add item 3.Undo last item "
                "4.View cart 5.Confirm order 0.Cancel\nChoice: ";
        int ch = readInt();

        if (ch == 1) showMenu();
        else if (ch == 2) {
            cout << "Enter item number: ";
            int n = readInt();
            if (n >= 1 && n <= N) {
                cart.push(n - 1);
                cout << itemNames[n - 1] << " added to cart.\n";
            } else cout << "Invalid item number.\n";
        }
        else if (ch == 3) {
            if (cart.empty()) cout << "Cart is empty.\n";
            else {
                cout << itemNames[cart.top()] << " removed from cart.\n";
                cart.pop();
            }
        }
        else if (ch == 4) showCart(cart);
        else if (ch == 5) {
            if (cart.empty()) { cout << "Add at least one item first.\n"; continue; }
            cout << "VIP order? (1 = Yes, 0 = No): ";
            int v = readInt();

            string items = "";
            int total = 0;
            while (!cart.empty()) {
                int i = cart.top(); cart.pop();
                items += itemNames[i] + ", ";
                total += itemPrices[i];
            }
            Order o = {id, name, items, total, v == 1, "Waiting in queue"};
            allOrders.push_back(o);
            orderQueue.push(allOrders.size() - 1);   // QUEUE: order waits

            cout << "\n===== ORDER PLACED =====\n";
            cout << "Customer : " << name << " (ID " << id << ")\n";
            cout << "Items    : " << items << endl;
            cout << "Total    : Rs " << total << endl;
            cout << "Type     : " << (o.vip ? "VIP" : "Normal") << endl;
            cout << "Status   : " << o.status << endl;
            return;
        }
        else if (ch == 0) { cout << "Order cancelled.\n"; return; }
        else cout << "Invalid choice.\n";
    }
}

void dispatchNext() {
    if (orderQueue.empty()) { cout << "No orders waiting in the queue.\n"; return; }
    int idx = orderQueue.top();
    orderQueue.pop();
    allOrders[idx].status = "Out for delivery";
    cout << "\nOrder of " << allOrders[idx].name << " (ID "
         << allOrders[idx].custId << ") is now OUT FOR DELIVERY.\n";
}

void markDelivered() {
    cout << "Enter customer ID: ";
    int id = readInt();
    int idx = findOrder(id);
    if (idx == -1) { cout << "Customer ID not found.\n"; return; }
    if (allOrders[idx].status != "Out for delivery") {
        cout << "This order is not out for delivery. Current status: "
             << allOrders[idx].status << endl;
        return;
    }
    allOrders[idx].status = "Delivered";
    cout << "Order of " << allOrders[idx].name << " is DELIVERED. Thank you!\n";
}

void trackOrder() {
    cout << "Enter customer ID: ";
    int id = readInt();
    int idx = findOrder(id);
    if (idx == -1) { cout << "Customer ID not found.\n"; return; }
    Order &o = allOrders[idx];
    cout << "\n----- ORDER STATUS -----\n";
    cout << "Customer : " << o.name << " (ID " << o.custId << ")\n";
    cout << "Items    : " << o.items << endl;
    cout << "Total    : Rs " << o.total << endl;
    cout << "Type     : " << (o.vip ? "VIP" : "Normal") << endl;
    cout << "Status   : " << o.status << endl;
}

void showAllOrders() {
    if (allOrders.empty()) { cout << "No orders yet.\n"; return; }
    cout << "\n" << left << setw(6) << "ID" << setw(16) << "Name"
         << setw(8) << "Total" << setw(9) << "Type" << "Status\n";
    cout << string(58, '-') << endl;
    for (auto &o : allOrders)
        cout << left << setw(6) << o.custId << setw(16) << o.name
             << setw(8) << o.total << setw(9) << (o.vip ? "VIP" : "Normal")
             << o.status << endl;
}

int main() {
    int ch;
    do {
        header();
        summary();
        cout << "1. New customer order\n"
                "2. Send next order for delivery\n"
                "3. Mark order as delivered\n"
                "4. Track an order\n"
                "5. View all orders\n"
                "0. Exit\nChoice: ";
        ch = readInt();
        switch (ch) {
            case 1: newCustomerOrder(); break;
            case 2: dispatchNext(); break;
            case 3: markDelivered(); break;
            case 4: trackOrder(); break;
            case 5: showAllOrders(); break;
            case 0: cout << "Thank you! Goodbye.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
    return 0;
}