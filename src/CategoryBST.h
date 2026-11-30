// ============================================================
// CategoryBST.h — Food categories in a BINARY SEARCH TREE
// DSA used : Binary Search Tree (key = category name, a string)
//   Insert .................... O(log n) average, O(n) worst
//   In-order traversal ........ O(n) — categories in A-Z order
// Why a second BST? The food BST (FoodBST.h) is keyed by numeric
// ID. This tree is keyed by category NAME, so it answers a
// different question: "which categories do we have, and how many
// items sit in each?" In-order traversal prints the categories
// alphabetically for free — no sorting step is needed, because
// the tree itself keeps them ordered. Each node also counts how
// many food items belong to its category.
// ============================================================
#ifndef CATEGORY_BST_H
#define CATEGORY_BST_H

#include <iostream>
#include <string>
#include <vector>

struct CatNode {
    std::string category;
    int count;
    CatNode *left, *right;
    CatNode(const std::string& c) : category(c), count(1), left(nullptr), right(nullptr) {}
};

class CategoryBST {
private:
    CatNode* root;

    CatNode* insertRec(CatNode* node, const std::string& c) {
        if (!node) return new CatNode(c);
        if (c < node->category)       node->left  = insertRec(node->left, c);
        else if (c > node->category)  node->right = insertRec(node->right, c);
        else node->count++;   // same category again: count another item
        return node;
    }

    void inorderRec(CatNode* node) const {
        if (!node) return;
        inorderRec(node->left);
        std::cout << "  " << node->category << " — " << node->count
                  << (node->count == 1 ? " item\n" : " items\n");
        inorderRec(node->right);
    }

    void destroyRec(CatNode* node) {
        if (!node) return;
        destroyRec(node->left);
        destroyRec(node->right);
        delete node;
    }

public:
    CategoryBST() : root(nullptr) {}
    ~CategoryBST() { destroyRec(root); }

    void insert(const std::string& c) { root = insertRec(root, c); }

    // Categories in alphabetical order — O(n)
    void inorder() const {
        if (!root) { std::cout << "  (no categories)\n"; return; }
        inorderRec(root);
    }
};

// Build a fresh category tree from the current inventory — O(n log n).
// Rebuilding on every view keeps the counts exact after any
// add / edit / delete, with no bookkeeping to get out of sync.
template <typename InventoryT>
void buildCategoryBST(const InventoryT& inv, CategoryBST& tree) {
    for (const auto& f : inv.toVector()) tree.insert(f.category);
}

#endif
