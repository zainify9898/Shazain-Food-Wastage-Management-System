// ============================================================
// Algorithms.h — Sorting + Searching over food records
//   Merge Sort (by expiry) ......... O(n log n) time, O(n) space
//   Merge Sort (by priority) ....... O(n log n) — same idea, score order
//   Merge Sort (by ID) ............. O(n log n) — feeds Binary Search
//   Linear Search (by category) .... O(n)
//   Binary Search (by ID) .......... O(log n) — needs ID-sorted data
// Expiry is "YYYY-MM-DD", so string comparison == date comparison.
// Priority score: the fewer days left, the more urgent the food.
//   score = daysLeft * 100 - quantity   (lower score = donate FIRST)
// ============================================================
#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "FoodItem.h"
#include <vector>
#include <string>

// ---- date helpers (no external libraries) --------------------
// Days from 2026-12-01 (project "today") to the given date.
// Simple civil-date maths: days since epoch via Howard Hinnant's
// algorithm, valid for all Gregorian dates.
static int daysSinceEpoch(int y, int m, int d) {
    y -= m <= 2;
    int era = (y >= 0 ? y : y - 399) / 400;
    int yoe = y - era * 400;
    int doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

static int daysToExpiry(const std::string& expiry) {
    int y = std::stoi(expiry.substr(0, 4));
    int m = std::stoi(expiry.substr(5, 2));
    int d = std::stoi(expiry.substr(8, 2));
    return daysSinceEpoch(y, m, d) - daysSinceEpoch(2026, 12, 1);
}

// Fresh (>3 days) / Expiring Soon (0-3 days) / Expired (<0 days)
static std::string freshness(const std::string& expiry) {
    int left = daysToExpiry(expiry);
    if (left < 0)  return "Expired";
    if (left <= 3) return "Expiring Soon";
    return "Fresh";
}

// ---- Merge Sort by expiry date (earliest first) ---------------
// Stable, O(n log n). The list is split in half, each half is
// sorted, then the two sorted halves are merged.
static void mergeByExpiry(std::vector<FoodItem>& a, int l, int m, int r) {
    std::vector<FoodItem> L(a.begin() + l, a.begin() + m + 1);
    std::vector<FoodItem> R(a.begin() + m + 1, a.begin() + r + 1);
    int i = 0, j = 0, k = l;
    while (i < (int)L.size() && j < (int)R.size())
        a[k++] = (L[i].expiry <= R[j].expiry) ? L[i++] : R[j++];
    while (i < (int)L.size()) a[k++] = L[i++];
    while (j < (int)R.size()) a[k++] = R[j++];
}

static void mergeSortByExpiry(std::vector<FoodItem>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSortByExpiry(a, l, m);
    mergeSortByExpiry(a, m + 1, r);
    mergeByExpiry(a, l, m, r);
}

// ---- Priority sort: soonest expiry first, larger qty first ----
// Merge sort by priority score (stable, O(n log n)).
// Lower score = higher priority. Hand-written merge sort, no
// <algorithm> needed — same pattern as mergeSortByExpiry.
static int priorityScore(const FoodItem& f) {
    return daysToExpiry(f.expiry) * 100 - f.quantity;
}

static void mergeByPriority(std::vector<FoodItem>& a, int l, int m, int r) {
    std::vector<FoodItem> L(a.begin() + l, a.begin() + m + 1);
    std::vector<FoodItem> R(a.begin() + m + 1, a.begin() + r + 1);
    int i = 0, j = 0, k = l;
    while (i < (int)L.size() && j < (int)R.size())
        a[k++] = (priorityScore(L[i]) <= priorityScore(R[j])) ? L[i++] : R[j++];
    while (i < (int)L.size()) a[k++] = L[i++];
    while (j < (int)R.size()) a[k++] = R[j++];
}

static void mergeSortByPriority(std::vector<FoodItem>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSortByPriority(a, l, m);
    mergeSortByPriority(a, m + 1, r);
    mergeByPriority(a, l, m, r);
}

static void sortByPriority(std::vector<FoodItem>& v) {
    if (!v.empty()) mergeSortByPriority(v, 0, (int)v.size() - 1);
}

// ---- Merge Sort by ID (feeds Binary Search) — O(n log n) -------
static void mergeById(std::vector<FoodItem>& a, int l, int m, int r) {
    std::vector<FoodItem> L(a.begin() + l, a.begin() + m + 1);
    std::vector<FoodItem> R(a.begin() + m + 1, a.begin() + r + 1);
    int i = 0, j = 0, k = l;
    while (i < (int)L.size() && j < (int)R.size())
        a[k++] = (L[i].id <= R[j].id) ? L[i++] : R[j++];
    while (i < (int)L.size()) a[k++] = L[i++];
    while (j < (int)R.size()) a[k++] = R[j++];
}

static void mergeSortById(std::vector<FoodItem>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSortById(a, l, m);
    mergeSortById(a, m + 1, r);
    mergeById(a, l, m, r);
}

// ---- Linear Search by category — O(n) -------------------------
static std::vector<FoodItem> searchByCategory(const std::vector<FoodItem>& v,
                                              const std::string& category) {
    std::vector<FoodItem> out;
    for (const auto& f : v)
        if (f.category == category) out.push_back(f);
    return out;
}

// ---- Binary Search by ID — O(log n) ---------------------------
// Precondition: v is sorted by ID ascending.
static int binarySearchById(const std::vector<FoodItem>& v, int id) {
    int l = 0, r = (int)v.size() - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (v[m].id == id) return m;
        if (v[m].id < id) l = m + 1; else r = m - 1;
    }
    return -1;
}

#endif
