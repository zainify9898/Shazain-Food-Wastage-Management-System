// ============================================================
// main.cpp — Food Wastage Management System (DSA Project, C++)
// DATA STRUCTURES USED
//   Linked List ... food inventory (Inventory.h)
//   Queue ......... donation requests, FIFO (DonationQueue.h)
//   Stack ......... undo history, LIFO (UndoStack.h)
//   BST ........... search food by ID in O(log n) (FoodBST.h)
//   Category BST .. categories A-Z with item counts (CategoryBST.h)
//   Graph + Dijkstra  shortest delivery route, O(N^2) (DeliveryGraph.h)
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
#include "FoodItem.h"
#include "Inventory.h"
#include "DonationQueue.h"
#include "UndoStack.h"
#include "FoodBST.h"
#include "CategoryBST.h"
#include "DeliveryGraph.h"
#include "Algorithms.h"
#include "Storage.h"

using namespace std;

static void clearInput() {
    cin.clear();
    cin.ignore(10000, '\n');   // discard the rest of the bad input line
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

// Quantity must be a positive number of servings.
static int readPositiveInt(const string& prompt) {
    while (true) {
        int v = readInt(prompt);
        if (v > 0) return v;
        cout << "  Quantity must be greater than 0. Try again.\n";
    }
}

// Non-empty text (name / donor).
static string readNonEmpty(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (!s.empty()) return s;
        cout << "  This field cannot be empty. Try again.\n";
    }
}

// Real calendar date in YYYY-MM-DD form (rejects 2026-13-40, 2026-02-30...).
static bool isValidDate(const string& s) {
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (s[i] < '0' || s[i] > '9') return false;
    }
    int y = stoi(s.substr(0, 4));
    int m = stoi(s.substr(5, 2));
    int d = stoi(s.substr(8, 2));
    if (m < 1 || m > 12 || d < 1) return false;
    static const int dim[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int maxD = dim[m - 1];
    if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)) maxD = 29;
    return d <= maxD;
}

static string readDate(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (isValidDate(s)) return s;
        cout << "  Invalid date. Use a real date in YYYY-MM-DD form.\n";
    }
}

// Category must be one of the six the project tracks.
static bool isValidCategory(const string& c) {
    static const string cats[] = {"Cooked","Bakery","Vegetables","Fruits","Dairy","Grains"};
    for (const auto& k : cats) if (c == k) return true;
    return false;
}

static string readCategory(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (isValidCategory(s)) return s;
        cout << "  Unknown category. Use Cooked / Bakery / Vegetables / Fruits / Dairy / Grains.\n";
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
                          int completed, int saved, int rejected) {
    auto items = inv.toVector();
    int available = 0, expiringSoon = 0, expired = 0, wasted = 0;
    for (const auto& f : items) {
        if (f.status == "Available") available++;
        string fr = freshness(f.expiry);
        if (fr == "Expiring Soon") expiringSoon++;
        if (fr == "Expired") { expired++; wasted += f.quantity; }
    }
    cout << "\n  ============ DASHBOARD ============\n";
    cout << "  (Sample / demo data — project date: 1 Dec 2026)\n";
    cout << "  Total Food Items ...... " << items.size() << "\n";
    cout << "  Available Donations ... " << available << "\n";
    cout << "  Pending Requests ...... " << q.size()
         << " (" << q.countByStatus("Accepted") << " accepted, "
         << q.countByStatus("Pending") << " awaiting review)\n";
    cout << "  Completed Donations ... " << completed << "\n";
    cout << "  Rejected Requests ..... " << rejected << "\n";
    cout << "  Total Food Saved ...... " << saved << " servings\n";
    cout << "  Expiring Soon (<=3d) .. " << expiringSoon << "\n";
    cout << "  Expired ............... " << expired << "\n";
    cout << "  ---- Monthly (December 2026) ----\n";
    cout << "  Donations this month .. " << completed << " (" << saved << " servings saved)\n";
    cout << "  Food wasted (expired) . " << wasted << " servings\n";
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
        DonationRequest r{stoi(p[0]), p[1], stoi(p[2]), stoi(p[3]),
                         p.size() >= 5 ? p[4] : "Pending"};
        requests.enqueue(r);
        nextRequestId = max(nextRequestId, r.requestId + 1);
    }
    // Rejected requests are kept in their own log (not in history.txt,
    // so they are never counted as completed donations).
    int rejected = (int)Storage::readLines("data/rejected.txt").size();
    int nextFoodId = 101;
    for (const auto& f : inv.toVector()) nextFoodId = max(nextFoodId, f.id + 1);
    int completed = 0, saved = 0;
    loadHistoryStats(completed, saved);

    cout << "\n==============================================\n";
    cout << "  SHAZAIN — Food Wastage Management System\n";
    cout << "  Save Food. Feed People. (DSA Project, C++)\n";
    cout << "==============================================\n";
    showDashboard(inv, requests, completed, saved, rejected);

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
             << "15. Edit Food Item\n"
             << "16. Delete Food Item\n"
             << "17. Review Next Request (Accept / Reject)\n"
             << "18. Find Shortest Delivery Route (Dijkstra)\n"
             << "19. View Categories (BST, A-Z)\n"
             << " 0. Save & Exit\n"
             << "Enter choice: ";
        if (!(cin >> choice)) { clearInput(); choice = -1; continue; }
        clearInput();

        if (choice == 1) {
            FoodItem f;
            f.id = nextFoodId++;
            f.name = readNonEmpty("  Food name: ");
            f.category = readCategory("  Category (Cooked/Bakery/Vegetables/Fruits/Dairy/Grains): ");
            f.quantity = readPositiveInt("  Quantity (servings): ");
            f.expiry = readDate("  Expiry date (YYYY-MM-DD): ");
            f.donor = readNonEmpty("  Donor name: ");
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
            if (!v.empty()) mergeSortById(v, 0, (int)v.size() - 1);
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
            r.receiver = readNonEmpty("  Receiver name: ");
            r.foodId = readInt("  Food ID requested: ");
            FoodItem* f = inv.findById(r.foodId);
            if (!f) { cout << "  No food with ID " << r.foodId << ". Request cancelled.\n"; continue; }
            r.quantity = readPositiveInt("  Quantity needed: ");
            if (r.quantity > f->quantity) {
                cout << "  Not enough available (have " << f->quantity << "). Request cancelled.\n";
                continue;
            }
            r.status = "Pending";
            requests.enqueue(r);
            cout << "  [OK] Request " << r.requestId << " queued (FIFO, Pending).\n";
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
            // Snapshot BEFORE the change, so Undo can restore it exactly.
            Operation op{"DONATE", *f, "Donated " + to_string(r.quantity) + " x " + f->name + " to " + r.receiver, r.quantity, r.requestId};
            f->quantity -= r.quantity;
            if (f->quantity == 0) f->status = "Donated";
            saved += r.quantity; completed++;
            Storage::logDonation(r, f->name, "data/history.txt");
            history.push(op);
            cout << "  [OK] Donated " << r.quantity << " x " << f->name << " to " << r.receiver << ".\n";
        }
        else if (choice == 10) {
            Operation op;
            if (!history.pop(op)) { cout << "  Nothing to undo.\n"; continue; }
            if (op.type == "ADD") {
                inv.removeById(op.item.id); bst.remove(op.item.id);
                cout << "  Undid ADD: removed ID " << op.item.id << ".\n";
            }
            else if (op.type == "EDIT") {
                FoodItem* f = inv.findById(op.item.id);
                if (f) { *f = op.item; cout << "  Undid EDIT: restored ID " << op.item.id << ".\n"; }
                else cout << "  Cannot undo EDIT: ID " << op.item.id << " no longer exists.\n";
            }
            else if (op.type == "DELETE") {
                inv.add(op.item); bst.insert(op.item);
                cout << "  Undid DELETE: restored ID " << op.item.id << ".\n";
            }
            else if (op.type == "DONATE") {
                FoodItem* f = inv.findById(op.item.id);
                if (f) {
                    f->quantity = op.item.quantity;   // back to the pre-donation amount
                    f->status = op.item.status;
                    saved -= op.qty; completed--;
                    // The history line for this donation is removed too,
                    // so the counters stay truthful.
                    Storage::removeLastDonation(op.requestId, "data/history.txt");
                    cout << "  Undid DONATE: restored " << op.qty << " x " << op.item.name << ".\n";
                } else cout << "  Cannot undo DONATE: ID " << op.item.id << " no longer exists.\n";
            }
            else cout << "  Undid: " << op.note << "\n";
        }
        else if (choice == 11) { cout << "\n-- Pending Requests (Queue, FIFO) --\n"; requests.display(); }
        else if (choice == 12) { cout << "\n-- Recent Operations (Stack, newest first) --\n"; history.display(); }
        else if (choice == 13) { showDashboard(inv, requests, completed, saved, rejected); }
        else if (choice == 14) {
            cout << "\n-- Donation History --\n";
            for (const string& s : Storage::readLines("data/history.txt")) cout << "  " << s << "\n";
            cout << "-- Rejected Requests --\n";
            for (const string& s : Storage::readLines("data/rejected.txt")) cout << "  " << s << "\n";
        }
        else if (choice == 15) {
            int id = readInt("  Enter Food ID to edit: ");
            FoodItem* f = inv.findById(id);
            if (!f) { cout << "  No food with ID " << id << ".\n"; continue; }
            cout << "  Current: "; printFoodLine(*f);
            FoodItem old = *f;   // snapshot for Undo
            f->quantity = readPositiveInt("  New quantity (servings): ");
            f->expiry = readDate("  New expiry date (YYYY-MM-DD): ");
            f->status = (f->quantity == 0) ? "Donated" : "Available";
            history.push({"EDIT", old, "Edited ID " + to_string(id)});
            cout << "  [OK] Food ID " << id << " updated.\n";
        }
        else if (choice == 16) {
            int id = readInt("  Enter Food ID to delete: ");
            FoodItem* f = inv.findById(id);
            if (!f) { cout << "  No food with ID " << id << ".\n"; continue; }
            FoodItem gone = *f;
            inv.removeById(id); bst.remove(id);   // list AND index stay in sync
            history.push({"DELETE", gone, "Deleted " + gone.name + " (ID " + to_string(id) + ")"});
            cout << "  [OK] Food ID " << id << " deleted.\n";
        }
        else if (choice == 17) {
            DonationRequest r;
            if (!requests.peek(r)) { cout << "  No pending requests to review.\n"; continue; }
            FoodItem* f = inv.findById(r.foodId);
            cout << "\n  Next request (front of queue):\n";
            cout << "  Request " << r.requestId << " | " << r.receiver << " wants "
                 << r.quantity << " x " << (f ? f->name : "(unknown food)")
                 << " (Food ID " << r.foodId << ") — Status: " << r.status << "\n";
            cout << "  1. Accept   2. Reject   0. Back\n";
            int a = readInt("  Your choice: ");
            if (a == 1) {
                requests.setFrontStatus("Accepted");
                cout << "  [OK] Request " << r.requestId << " Accepted. It stays in the queue until processed.\n";
            } else if (a == 2) {
                requests.dequeue(r);
                Storage::logRejected(r, f ? f->name : "Unknown", "data/rejected.txt");
                rejected++;
                cout << "  [OK] Request " << r.requestId << " Rejected and logged.\n";
            } else cout << "  Review cancelled.\n";
        }
        else if (choice == 18) {
            DeliveryGraph::showLocations();
            int source = readInt("\n  Enter starting location number: ");
            int destination = readInt("  Enter destination location number: ");
            if (source < 1 || source > DeliveryGraph::N ||
                destination < 1 || destination > DeliveryGraph::N) {
                cout << "  Invalid location number!\n";
                continue;
            }
            std::vector<int> route;
            int totalKm = 0;
            if (DeliveryGraph::shortestRoute(source - 1, destination - 1, route, totalKm))
                DeliveryGraph::printRoute(route, totalKm);
            else
                cout << "\n  No route available!\n";
        }
        else if (choice == 19) {
            cout << "\n-- Food Categories (BST, in-order = A-Z) --\n";
            CategoryBST tree;
            buildCategoryBST(inv, tree);
            tree.inorder();
        }
        else if (choice == 0) {
            Storage::saveInventory(inv, "data/food_data.txt");
            Storage::saveRequests(requests, "data/requests.txt");
            cout << "\n  Data saved. Thank you — every meal saved counts!\n";
        }
        else cout << "  Invalid choice. Try again.\n";
    }
    return 0;
}
