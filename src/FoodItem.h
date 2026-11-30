// ============================================================
// FoodItem.h — Data model for one food record
// Project : Food Wastage Management System (DSA, C++)
// ============================================================
#ifndef FOOD_ITEM_H
#define FOOD_ITEM_H

#include <string>

// One food record. Expiry is stored as "YYYY-MM-DD" so that
// plain string comparison gives correct chronological order.
struct FoodItem {
    int id;                 // unique food ID
    std::string name;       // e.g. "Vegetable Biryani"
    std::string category;   // Cooked, Bakery, Vegetables, Fruits, Dairy, Grains
    int quantity;           // servings (or kg) available
    std::string expiry;     // YYYY-MM-DD
    std::string donor;      // donor name
    std::string status;     // Available | Reserved | Donated | Expired
};

// One donation request (stored in the Queue).
struct DonationRequest {
    int requestId;
    std::string receiver;   // receiver / NGO name
    int foodId;             // food item requested
    int quantity;           // servings requested
};

// One recorded operation (stored in the Undo Stack).
struct Operation {
    std::string type;       // ADD | DELETE | DONATE
    FoodItem item;          // snapshot of the affected food item
    std::string note;       // human-readable description
};

#endif
