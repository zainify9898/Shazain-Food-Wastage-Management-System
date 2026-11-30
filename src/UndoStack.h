// ============================================================
// UndoStack.h — Recent operations + UNDO as a STACK (LIFO)
// DSA used : Stack (linked-list based)
//   Push (record operation) ... O(1)
//   Pop (undo last) ........... O(1)
// Why a stack? Undo must reverse the MOST RECENT action first.
// That is exactly LIFO behaviour — the same idea as Ctrl+Z.
// ============================================================
#ifndef UNDO_STACK_H
#define UNDO_STACK_H

#include "FoodItem.h"
#include <iostream>

struct SNode {
    Operation data;
    SNode* next;
    SNode(const Operation& o) : data(o), next(nullptr) {}
};

class UndoStack {
private:
    SNode* top;
    int count;

public:
    UndoStack() : top(nullptr), count(0) {}
    ~UndoStack() {
        while (top) { SNode* t = top; top = top->next; delete t; }
    }

    bool isEmpty() const { return top == nullptr; }
    int size() const { return count; }

    // Record an operation — O(1)
    void push(const Operation& op) {
        SNode* n = new SNode(op);
        n->next = top;
        top = n;
        count++;
    }

    // Undo the most recent operation — O(1). False if empty.
    bool pop(Operation& out) {
        if (!top) return false;
        SNode* t = top;
        out = t->data;
        top = top->next;
        delete t; count--;
        return true;
    }

    // Show recent operations, newest first — O(n)
    void display() const {
        if (!top) { std::cout << "  (no operations yet)\n"; return; }
        int i = 1;
        for (SNode* p = top; p; p = p->next)
            std::cout << "  " << i++ << ". [" << p->data.type << "] " << p->data.note << "\n";
    }
};

#endif
