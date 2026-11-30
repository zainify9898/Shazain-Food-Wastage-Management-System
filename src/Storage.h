// ============================================================
// Storage.h — Permanent storage with C++ FILE HANDLING
// No database is used (project requirement). Records are kept
// in plain text files, one record per line, fields separated
// by '|'. The program loads them at start and saves on exit.
//   food_data.txt ..... inventory (id|name|category|qty|expiry|donor|status)
//   donors.txt ........ donor name | type | city
//   receivers.txt ..... receiver name | type | city
//   requests.txt ...... requestId|receiver|foodId|quantity
//   history.txt ....... completed donations log
// ============================================================
#ifndef STORAGE_H
#define STORAGE_H

#include "FoodItem.h"
#include "Inventory.h"
#include "DonationQueue.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

static std::vector<std::string> splitLine(const std::string& line, char delim = '|') {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string token;
    while (std::getline(ss, token, delim)) parts.push_back(token);
    return parts;
}

class Storage {
public:
    // Load inventory from food_data.txt — O(n)
    static void loadInventory(Inventory& inv, const std::string& file) {
        std::ifstream in(file);
        if (!in) return;
        std::string line;
        while (std::getline(in, line)) {
            if (line.empty()) continue;
            auto p = splitLine(line);
            if (p.size() < 7) continue;
            FoodItem f{std::stoi(p[0]), p[1], p[2], std::stoi(p[3]), p[4], p[5], p[6]};
            inv.add(f);
        }
    }

    // Save inventory to food_data.txt — O(n)
    static void saveInventory(const Inventory& inv, const std::string& file) {
        std::ofstream out(file);
        for (const auto& f : inv.toVector())
            out << f.id << '|' << f.name << '|' << f.category << '|'
                << f.quantity << '|' << f.expiry << '|' << f.donor << '|'
                << f.status << '\n';
    }

    // Append one completed donation to history.txt — O(1)
    static void logDonation(const DonationRequest& r, const std::string& foodName,
                            const std::string& file) {
        std::ofstream out(file, std::ios::app);
        out << "Request " << r.requestId << ": " << r.quantity << " x " << foodName
            << " -> " << r.receiver << " (COMPLETED)\n";
    }

    // Read a whole text file into lines (donors / receivers / history)
    static std::vector<std::string> readLines(const std::string& file) {
        std::vector<std::string> lines;
        std::ifstream in(file);
        std::string line;
        while (std::getline(in, line))
            if (!line.empty()) lines.push_back(line);
        return lines;
    }
};

#endif
