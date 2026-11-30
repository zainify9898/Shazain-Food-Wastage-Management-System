// ============================================================
// Storage.h — Permanent storage with C++ FILE HANDLING
// No database is used (project requirement). Records are kept
// in plain text files, one record per line, fields separated
// by '|'. The program loads them at start and saves on exit.
//   food_data.txt ..... inventory (id|name|category|qty|expiry|donor|status)
//   donors.txt ........ donor name | type | city
//   receivers.txt ..... receiver name | type | city
//   requests.txt ...... requestId|receiver|foodId|quantity|status
//                         (status: Pending | Accepted; old 4-field lines
//                          load as Pending)
//   history.txt ....... completed donations log (with date)
//   rejected.txt ...... rejected requests log (with date)
// ============================================================
#ifndef STORAGE_H
#define STORAGE_H

#include "FoodItem.h"
#include "Inventory.h"
#include "DonationQueue.h"
#include <fstream>
#include <vector>
#include <string>

// Split one line on '|' by hand — no <sstream> needed.
static std::vector<std::string> splitLine(const std::string& line, char delim = '|') {
    std::vector<std::string> parts;
    std::string cur;
    for (char ch : line) {
        if (ch == delim) { parts.push_back(cur); cur.clear(); }
        else cur += ch;
    }
    parts.push_back(cur);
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

    // Save the whole request queue (with statuses) — O(n).
    // Called on exit so Accept/Reject decisions survive a restart.
    static void saveRequests(const DonationQueue& q, const std::string& file) {
        std::ofstream out(file);
        for (const auto& r : q.toVector())
            out << r.requestId << '|' << r.receiver << '|' << r.foodId << '|'
                << r.quantity << '|' << r.status << '\n';
    }

    // Append one completed donation to history.txt — O(1).
    // The date is the project's fixed "today" (1 Dec 2026, same date
    // the expiry/priority maths uses) so monthly stats can group by it.
    static void logDonation(const DonationRequest& r, const std::string& foodName,
                            const std::string& file) {
        std::ofstream out(file, std::ios::app);
        out << "Request " << r.requestId << ": " << r.quantity << " x " << foodName
            << " -> " << r.receiver << " (COMPLETED) [2026-12-01]\n";
    }

    // Append one rejected request to rejected.txt — O(1)
    static void logRejected(const DonationRequest& r, const std::string& foodName,
                            const std::string& file) {
        std::ofstream out(file, std::ios::app);
        out << "Request " << r.requestId << ": " << r.quantity << " x " << foodName
            << " -> " << r.receiver << " (REJECTED) [2026-12-01]\n";
    }

    // Remove the last history line for a request (undo of a donation) — O(n)
    static void removeLastDonation(int requestId, const std::string& file) {
        auto lines = readLines(file);
        for (int i = (int)lines.size() - 1; i >= 0; --i) {
            if (lines[i].rfind("Request " + std::to_string(requestId) + ":", 0) == 0) {
                lines.erase(lines.begin() + i);
                break;
            }
        }
        std::ofstream out(file);
        for (const auto& l : lines) out << l << '\n';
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
