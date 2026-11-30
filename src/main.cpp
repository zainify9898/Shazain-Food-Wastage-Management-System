// ============================================================
// main.cpp — Food Wastage Management System (DSA Project, C++)
// DATA STRUCTURES USED
//   Linked List ... food inventory (Inventory.h)
//   Queue ......... donation requests, FIFO (DonationQueue.h)
//   Stack ......... undo history, LIFO (UndoStack.h)
//   BST ........... search food by ID in O(log n) (FoodBST.h)
//   Merge Sort .... expiry-based sorting, O(n log n)
//   Linear Search . search by category, O(n)
//   Binary Search . search by ID on sorted data, O(log n)
// STORAGE: plain text files only — no database (see Storage.h).
// COMPILE:  g++ -std=c++17 -o food_system main.cpp
// RUN:      ./food_system
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include "FoodItem.h"
#include "Inventory.h"
#include "DonationQueue.h"
#include "UndoStack.h"
#include "FoodBST.h"
#include "Algorithms.h"
#include "Storage.h"

using namespace std;

static void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static string readLine(const string& prompt) {
    cout << prompt;
    string s; getline(cin, s);
    return s;
}

static int readInt(const string& prompt) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v) { clearInput(); return v; }
        cout << "  Please enter a number.\n";
        clearInput();
    }
}

// Count completed donations + total food saved from history.txt
static void loadHistoryStats(int& completed, int& saved) {
    completed = 0; saved = 0;
    for (const string& line : Storage::readLines("data/history.txt")) {
        completed++;
        size_t colon = line.find(':');
        if (colon != string::npos) {
            try { saved += stoi(line.substr(colon + 1)); } catch (...) {}
        }
    }
}

static void showDashboard(const Inventory& inv, const DonationQueue& q,
                          int completed, int saved) {
    auto items = inv.toVector();
    int available = 0, expiringSoon = 0, expired = 0;
    for (const auto& f : items) {
        if (f.status == "Available") available++;
        string fr = freshness(f.expiry);
        if (fr == "Expiring Soon") expiringSoon++;
        if (fr == "Expired") expired++;
    }
    cout << "\n  ============ DASHBOARD ============\n";
    cout << "  Total Food Items ...... " << items.size() << "\n";
    cout << "  Available Donations ... " << available << "\n";
    cout << "  Pending Requests ...... " << q.size() << "\n";
    cout << "  Completed Donations ... " << completed << "\n";
    cout << "  Total Food Saved ...... " << saved << " servings\n";
    cout << "  Expiring Soon (<=3d) .. " << expiringSoon << "\n";
    cout << "  Expired ............... " << expired << "\n";
    cout << "  ---- Food by Category ----\n";
    vector<string> cats = {"Cooked","Bakery","Vegetables","Fruits","Dairy","Grains"};
    for (const string& c : cats) {
        int n = 0; for (const auto& f : items) if (f.category == c) n++;
        cout << "  " << c << string(12 - (int)c.length() > 0 ? 12 - (int)c.length() : 1, ' ')
             << string(n, '#') << " (" << n << ")\n";
    }
    cout << "  ===================================\n";
}

static void printFoodLine(const FoodItem& f) {
    cout << "  ID " << f.id << " | " << f.name << " | " << f.category
         << " | Qty " << f.quantity << " | Exp " << f.expiry
         << " (" << daysToExpiry(f.expiry) << "d left, " << freshness(f.expiry) << ")"
         << " | " << f.donor << " | " << f.status << "\n";
}

int main() {
    Inventory inv;
    DonationQueue requests;
    UndoStack history;
    FoodBST bst;

    Storage::loadInventory(inv, "data/food_data.txt");
    for (const auto& f : inv.toVector()) bst.insert(f);
    int nextRequestId = 1;
    for (const string& line : Storage::readLines("data/requests.txt")) {
        auto p = splitLine(line);
        if (p.size() < 4) continue;
        DonationRequest r{stoi(p[0]), p[1], stoi(p[2]), stoi(p[3])};
        requests.enqueue(r);
        nextRequestId = max(nextRequestId, r.requestId + 1);
    }
    int nextFoodId = 101;
    for (const auto& f : inv.toVector()) nextFoodId = max(nextFoodId, f.id + 1);
    int completed = 0, saved = 0;
    loadHistoryStats(completed, saved);

    cout << "\n==============================================\n";
    cout << "  SHAZAIN — Food Wastage Management System\n";
    cout << "  Save Food. Feed People. (DSA Project, C++)\n";
    cout << "==============================================\n";
    showDashboard(inv, requests, completed, saved);

    int choice = -1;
    while (choice != 0) {
        cout << "\n---------- MAIN MENU ----------\n"
             << " 1. Add Food Item\n"
             << " 2. View Inventory (Linked List order)\n"
             << " 3. View Inventory Sorted by Expiry (Merge Sort)\n"
             << " 4. View Priority List (Donate First)\n"
             << " 5. Search Food by ID (BST - O(log n))\n"
             << " 6. Search Food by Category (Linear Search)\n"
             << " 7. View Donors & Receivers\n"
             << " 8. Add Donation Request (Queue)\n"
             << " 9. Process Next Request (FIFO)\n"
             << "10. Undo Last Operation (Stack)\n"
             << "11. View Pending Requests\n"
             << "12. View Recent Operations\n"
             << "13. Dashboard & Statistics\n"
             << "14. Donation History\n"
             << " 0. Save & Exit\n"
             << "Enter choice: ";
        if (!(cin >> choice)) { clearInput(); choice = -1; continue; }
        clearInput();

        if (choice == 1) {
            FoodItem f;
            f.id = nextFoodId++;
            f.name = readLine("  Food name: ");
            f.category = readLine("  Category (Cooked/Bakery/Vegetables/Fruits/Dairy/Grains): ");
            f.quantity = readInt("  Quantity (servings): ");
            f.expiry = readLine("  Expiry date (YYYY-MM-DD): ");
            f.donor = readLine("  Donor name: ");
            f.status = "Available";
            inv.add(f); bst.insert(f);
            history.push({"ADD", f, "Added " + f.name + " (ID " + to_string(f.id) + ")"});
            cout << "  [OK] Food added with ID " << f.id << ".\n";
        }
        else if (choice == 2) { cout << "\n-- Inventory (Linked List) --\n"; inv.display(); }
        else if (choice == 3) {
            auto v = inv.toVector();
            if (!v.empty()) mergeSortByExpiry(v, 0, (int)v.size() - 1);
            cout << "\n-- Sorted by Expiry (Merge Sort, O(n log n)) --\n";
            for (const auto& f : v) printFoodLine(f);
        }
        else if (choice == 4) {
            auto v = inv.toVector();
            sortByPriority(v);
            cout << "\n-- Priority List (soonest expiry first) --\n";
            int rank = 1;
            for (const auto& f : v)
                cout << "  " << rank++ << ". ", printFoodLine(f);
        }
        else if (choice == 5) {
            int id = readInt("  Enter Food ID: ");
            FoodItem* f = bst.search(id);
            if (f) { cout << "  Found (BST search, O(log n)):\n"; printFoodLine(*f); }
            else cout << "  BST: No food with ID " << id << ".\n";
            // Same search with Binary Search on an ID-sorted copy — O(log n)
            auto v = inv.toVector();
            sort(v.begin(), v.end(), [](const FoodItem& a, const FoodItem& b){ return a.id < b.id; });
            int idx = binarySearchById(v, id);
            if (idx >= 0) cout << "  Binary Search agrees: found at sorted position " << idx << ".\n";
            else cout << "  Binary Search agrees: ID not present.\n";
        }
        else if (choice == 6) {
            string cat = readLine("  Enter category: ");
            auto res = searchByCategory(inv.toVector(), cat);
            cout << "  Found " << res.size() << " item(s) in '" << cat << "' (Linear Search, O(n)):\n";
            for (const auto& f : res) printFoodLine(f);
        }
        else if (choice == 7) {
            cout << "\n-- Donors --\n";
            for (const string& s : Storage::readLines("data/donors.txt")) cout << "  " << s << "\n";
            cout << "-- Receivers --\n";
            for (const string& s : Storage::readLines("data/receivers.txt")) cout << "  " << s << "\n";
        }
        else if (choice == 8) {
            DonationRequest r;
            r.requestId = nextRequestId++;
            r.receiver = readLine("  Receiver name: ");
            r.foodId = readInt("  Food ID requested: ");
            r.quantity = readInt("  Quantity needed: ");
            requests.enqueue(r);
            cout << "  [OK] Request " << r.requestId << " queued (FIFO).\n";
        }
        else if (choice == 9) {
            DonationRequest r;
            if (!requests.dequeue(r)) { cout << "  No pending requests.\n"; continue; }
            FoodItem* f = inv.findById(r.foodId);
            if (!f) { cout << "  Food ID " << r.foodId << " not found. Request skipped.\n"; continue; }
            if (f->quantity < r.quantity) {
                cout << "  Not enough quantity (have " << f->quantity << ", need " << r.quantity << ").\n";
                continue;
            }
            f->quantity -= r.quantity;
            if (f->quantity == 0) f->status = "Donated";
            saved += r.quantity; completed++;
            Storage::logDonation(r, f->name, "data/history.txt");
            history.push({"DONATE", *f, "Donated " + to_string(r.quantity) + " x " + f->name + " to " + r.receiver});
            cout << "  [OK] Donated " << r.quantity << " x " << f->name << " to " << r.receiver << ".\n";
        }
        else if (choice == 10) {
            Operation op;
            if (!history.pop(op)) { cout << "  Nothing to undo.\n"; continue; }
            if (op.type == "ADD") { inv.removeById(op.item.id); cout << "  Undid ADD: removed ID " << op.item.id << ".\n"; }
            else if (op.type == "DONATE") { cout << "  Undid DONATE: " << op.note << " (quantity restore is manual in this demo).\n"; }
            else cout << "  Undid: " << op.note << "\n";
        }
        else if (choice == 11) { cout << "\n-- Pending Requests (Queue, FIFO) --\n"; requests.display(); }
        else if (choice == 12) { cout << "\n-- Recent Operations (Stack, newest first) --\n"; history.display(); }
        else if (choice == 13) { showDashboard(inv, requests, completed, saved); }
        else if (choice == 14) {
            cout << "\n-- Donation History --\n";
            for (const string& s : Storage::readLines("data/history.txt")) cout << "  " << s << "\n";
        }
        else if (choice == 0) {
            Storage::saveInventory(inv, "data/food_data.txt");
            cout << "\n  Data saved. Thank you — every meal saved counts!\n";
        }
        else cout << "  Invalid choice. Try again.\n";
    }
    return 0;
}
