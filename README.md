# SHAZAIN — Food Wastage Management System

> **Save Food. Feed People.** A complete university-level Data Structures & Algorithms project in pure C++ — with a premium interactive dashboard.

![C++](https://img.shields.io/badge/C%2B%2B-17-blue)
![DSA](https://img.shields.io/badge/DSA-6%20structures-green)
![Database](https://img.shields.io/badge/Database-None%20(text%20files)-orange)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20macOS%20%7C%20Linux-lightgrey)

**Live demo:** https://shazain-web-vercel.vercel.app

---

## What is this?

Restaurants, bakeries and farms donate surplus food before it expires. Shelters and community kitchens request it. **Shazain** prioritises food that is about to expire, serves requests fairly (first come, first served) and keeps a full donation history — all built on **genuine DSA implementations**, not simulations.

## Features

- **Complete CRUD** — Add, Edit, Delete, View and Search food records (with input validation)
- **Smart prioritisation** — food closest to expiry is donated first (`priority = daysLeft × 100 − quantity`)
- **Donation workflow** — Donor → Registration → Request → Receiver → Completed, with request statuses (Pending → Accepted → Completed / Rejected)
- **Exact Undo** — every operation can be undone, including donations (quantity and history are restored)
- **Real statistics** — live dashboard, monthly donation & wastage stats, category analytics
- **Interactive donation map** — fictional demo locations with selectable markers and routes
- **DSA Demonstration Lab** — visual walkthrough of every data structure on the real data
- **Persistent storage** — plain text files only. No SQL, no database, no setup
- **Mobile responsive** — the dashboard works on phone, tablet and desktop

## Data structures (all genuinely implemented)

| Structure | Used for | Complexity |
|---|---|---|
| Linked List | Food inventory | Insert O(1), search/delete O(n) |
| Queue (FIFO) | Donation requests | Enqueue / dequeue O(1) |
| Stack (LIFO) | Undo history | Push / pop O(1) |
| Binary Search Tree | Food search by ID | O(log n) average |
| Category BST | Categories A-Z with item counts | O(log n) average |
| Graph + Dijkstra | Shortest delivery route (6 places) | O(N²) |
| Merge Sort | Expiry-based sorting | O(n log n) |
| Linear Search | Search by category | O(n) |
| Binary Search | Search by ID on sorted data | O(log n) |

Full proofs and viva Q&As: [`docs/DSA_Complexity_Guide.md`](docs/DSA_Complexity_Guide.md)

## Project structure

```
Shazain_Food_Wastage_Management_System/
├── src/                  # C++ source (8 files)
│   ├── main.cpp          # Menu, dashboard, all features
│   ├── FoodItem.h        # Data model
│   ├── Inventory.h       # Singly linked list
│   ├── DonationQueue.h   # FIFO queue
│   ├── UndoStack.h       # LIFO undo stack
│   ├── FoodBST.h         # Binary search tree
│   ├── CategoryBST.h     # BST keyed by category name (A-Z + counts)
│   ├── DeliveryGraph.h   # Road network + Dijkstra shortest route
│   ├── Algorithms.h      # Merge sort, searches, date maths
│   └── Storage.h         # Text-file persistence
├── data/                 # Seed data (text files, no database)
├── docs/                 # DSA guide + viva guide
├── web-demo/             # Interactive dashboard (open index.html)
├── Project_Report.docx   # Full project report
├── Presentation.pptx     # 13 presentation slides
├── Flowchart.png         # Program flowchart
├── Architecture.png      # System architecture
└── Sample_Output.txt     # Verified demo run (329 lines)
```

## How to run

```bash
g++ -std=c++17 -Isrc -o food_system src/main.cpp
./food_system        # Windows: food_system.exe
```

No libraries to install. No database to set up. Run from the project root folder (the program reads `data/` on start and saves on exit).

**Try it in 2 minutes:** run the program → press `3` (Merge Sort by expiry) → press `5`, enter `102` (BST search) → press `9` twice (FIFO donations) → press `13` (dashboard) → press `0` (save & exit).

## Screenshots & diagrams

**System architecture**

![Architecture](Architecture.png)

**Program flowchart**

![Flowchart](Flowchart.png)

## Verified results

- Compiles with `g++ -std=c++17 -Wall -Wextra`: **0 errors, 0 warnings**
- Sample data: 8 items, 275 servings; priority order (by score = daysLeft × 100 − quantity) `105, 102, 108, 101, 106, 103, 104, 107`
- Scripted demo (see `Sample_Output.txt`): validation rejects bad input, Edit/Delete/Undo work, FIFO donates 30 bread → Edhi Shelter, final dashboard shows pending 1, completed 3, saved 65, rejected 1
- Dashboard: working FIFO button (saved 35 → 65 → 85), DSA lab, monthly charts, mobile responsive

## Viva preparation

- [`docs/VIVA_GUIDE.md`](docs/VIVA_GUIDE.md) — 5–7 minute step-by-step demo script
- [`docs/DSA_Complexity_Guide.md`](docs/DSA_Complexity_Guide.md) — complexity table, worked example, 7 likely questions with answers
