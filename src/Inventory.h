// ============================================================
// Inventory.h — Food inventory as a SINGLY LINKED LIST
// DSA used : Linked List
//   Insert at head ............ O(1)
//   Delete / search by ID ..... O(n)
//   Display all ............... O(n)
// Why a linked list? The inventory grows and shrinks all day
// (donations arrive, food is collected), so a dynamic structure
// with no fixed size and O(1) insertion is the natural fit.
// ============================================================
#ifndef INVENTORY_H
#define INVENTORY_H

#include "FoodItem.h"
#include <iostream>
#include <vector>

struct Node {
    FoodItem data;
    Node* next;
    Node(const FoodItem& f) : data(f), next(nullptr) {}
};

class Inventory {
private:
    Node* head;
    int count;

public:
    Inventory() : head(nullptr), count(0) {}
    ~Inventory() { clear(); }

    void clear() {
        while (head) { Node* t = head; head = head->next; delete t; }
        count = 0;
    }

    int size() const { return count; }

    // Insert at head — O(1)
    void add(const FoodItem& item) {
        Node* n = new Node(item);
        n->next = head;
        head = n;
        count++;
    }

    // Search by ID — O(n)
    FoodItem* findById(int id) {
        for (Node* p = head; p; p = p->next)
            if (p->data.id == id) return &p->data;
        return nullptr;
    }

    // Delete by ID — O(n)
    bool removeById(int id) {
        Node *p = head, *prev = nullptr;
        while (p) {
            if (p->data.id == id) {
                if (prev) prev->next = p->next; else head = p->next;
                delete p; count--;
                return true;
            }
            prev = p; p = p->next;
        }
        return false;
    }

    // Update quantity / status of one record — O(n)
    bool update(int id, int newQty, const std::string& newStatus) {
        FoodItem* f = findById(id);
        if (!f) return false;
        f->quantity = newQty;
        f->status = newStatus;
        return true;
    }

    // Copy the list into a vector (used by sorting / searching) — O(n)
    std::vector<FoodItem> toVector() const {
        std::vector<FoodItem> v;
        for (Node* p = head; p; p = p->next) v.push_back(p->data);
        return v;
    }

    // Display every record — O(n)
    void display() const {
        if (!head) { std::cout << "  (inventory is empty)\n"; return; }
        std::cout << "  ID   Name                     Category     Qty  Expiry      Donor            Status\n";
        std::cout << "  --------------------------------------------------------------------------------\n";
        for (Node* p = head; p; p = p->next) {
            const FoodItem& f = p->data;
            std::cout << "  " << f.id;
            std::cout << "   " << f.name << std::string(25 - (int)f.name.length() > 0 ? 25 - (int)f.name.length() : 1, ' ');
            std::cout << f.category << std::string(13 - (int)f.category.length() > 0 ? 13 - (int)f.category.length() : 1, ' ');
            std::cout << f.quantity << "   " << f.expiry << "   ";
            std::cout << f.donor << std::string(17 - (int)f.donor.length() > 0 ? 17 - (int)f.donor.length() : 1, ' ');
            std::cout << f.status << "\n";
        }
    }
};

#endif
