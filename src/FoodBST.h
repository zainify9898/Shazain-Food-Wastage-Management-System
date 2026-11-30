// ============================================================
// FoodBST.h — Food records in a BINARY SEARCH TREE (key = ID)
// DSA used : Binary Search Tree
//   Insert .................... O(log n) average, O(n) worst
//   Search by ID .............. O(log n) average, O(n) worst
//   In-order traversal ........ O(n) — prints records sorted by ID
// Why a BST? The linked list finds an ID in O(n). The BST finds
// the same ID in O(log n) by discarding half the tree at every
// step: go left if the ID is smaller, right if it is larger.
// (Worst case O(n) happens only if IDs arrive already sorted
// and the tree degenerates into a line.)
// ============================================================
#ifndef FOOD_BST_H
#define FOOD_BST_H

#include "FoodItem.h"
#include <iostream>

struct BSTNode {
    FoodItem data;
    BSTNode *left, *right;
    BSTNode(const FoodItem& f) : data(f), left(nullptr), right(nullptr) {}
};

class FoodBST {
private:
    BSTNode* root;

    BSTNode* insertRec(BSTNode* node, const FoodItem& f) {
        if (!node) return new BSTNode(f);
        if (f.id < node->data.id)       node->left  = insertRec(node->left, f);
        else if (f.id > node->data.id)  node->right = insertRec(node->right, f);
        // equal ID: ignore (IDs are unique)
        return node;
    }

    BSTNode* searchRec(BSTNode* node, int id) const {
        if (!node || node->data.id == id) return node;
        if (id < node->data.id) return searchRec(node->left, id);
        return searchRec(node->right, id);
    }

    void inorderRec(BSTNode* node) const {
        if (!node) return;
        inorderRec(node->left);
        std::cout << "  ID " << node->data.id << " — " << node->data.name
                  << " (" << node->data.category << ", Qty " << node->data.quantity
                  << ", Exp " << node->data.expiry << ")\n";
        inorderRec(node->right);
    }

    // Standard BST delete — O(log n) average, O(n) worst.
    // Two children: replace with the inorder successor (smallest in
    // the right subtree) and delete the successor node.
    BSTNode* removeRec(BSTNode* node, int id) {
        if (!node) return nullptr;
        if (id < node->data.id)       node->left  = removeRec(node->left, id);
        else if (id > node->data.id)  node->right = removeRec(node->right, id);
        else {
            if (!node->left)  { BSTNode* r = node->right; delete node; return r; }
            if (!node->right) { BSTNode* l = node->left;  delete node; return l; }
            BSTNode* succ = node->right;
            while (succ->left) succ = succ->left;
            node->data = succ->data;
            node->right = removeRec(node->right, succ->data.id);
        }
        return node;
    }

    void destroyRec(BSTNode* node) {
        if (!node) return;
        destroyRec(node->left);
        destroyRec(node->right);
        delete node;
    }

public:
    FoodBST() : root(nullptr) {}
    ~FoodBST() { destroyRec(root); }

    void insert(const FoodItem& f) { root = insertRec(root, f); }

    // Delete by ID — O(log n) average, O(n) worst
    void remove(int id) { root = removeRec(root, id); }

    // Search by ID — O(log n) average
    FoodItem* search(int id) {
        BSTNode* n = searchRec(root, id);
        return n ? &n->data : nullptr;
    }

    // In-order traversal = records in ascending ID order — O(n)
    void inorder() const {
        if (!root) { std::cout << "  (BST is empty)\n"; return; }
        inorderRec(root);
    }
};

#endif
