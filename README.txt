================================================================
  SHAZAIN — Food Wastage Management System (DSA Project, C++ ONLY)
  Save Food. Feed People.
================================================================

WHAT IS THIS?
-------------
A university-level Data Structures & Algorithms project in pure C++.
Restaurants, bakeries and farms donate surplus food before it
expires; shelters and community kitchens request it. The system
prioritises food that is about to expire, serves requests fairly
(first come, first served) and keeps a full donation history.

DATA STRUCTURES USED (all genuinely implemented, no fakes)
----------------------------------------------------------
  Linked List .... Food inventory (add / delete / view) — Inventory.h
  Queue (FIFO) ... Donation requests — DonationQueue.h
  Stack (LIFO) ... Undo history / recent operations — UndoStack.h
  BST ............ Search food by ID in O(log n), delete in O(log n) — FoodBST.h
  Category BST ... Categories A-Z with item counts — CategoryBST.h
  Graph + Dijkstra  Shortest delivery route, O(N^2) — DeliveryGraph.h
  Merge Sort ..... Sort by expiry date, O(n log n) — Algorithms.h
  Priority Sort .. Soonest expiry + largest quantity first
  Linear Search .. Search by category, O(n)
  Binary Search .. Search by ID on sorted data, O(log n)
  File Handling .. All data in plain text files — NO database.

Full complexity table + proofs: see DSA_Complexity_Guide.md
Viva demonstration script: see VIVA_GUIDE.md

FOLDER STRUCTURE
----------------
  src/
    main.cpp ......... Menu, dashboard, all features wired together
    FoodItem.h ....... Data model (FoodItem, DonationRequest, Operation)
    Inventory.h ...... Singly linked list inventory
    DonationQueue.h .. FIFO queue of donation requests
    UndoStack.h ...... LIFO undo stack
    FoodBST.h ........ Binary search tree keyed by food ID
    CategoryBST.h .... BST keyed by category name (A-Z + counts)
    DeliveryGraph.h .. Road network + Dijkstra shortest route
    Algorithms.h ..... Merge sort, priority sort, linear + binary search,
                       date maths, freshness labels
    Storage.h ........ Text-file load / save (no SQL, no database)
  data/
    food_data.txt .... 8 food records (id|name|category|qty|expiry|donor|status)
    donors.txt ....... 8 donors (name|type|city)
    receivers.txt .... 5 receivers (name|type|city)
    requests.txt ..... 3 pending requests (reqId|receiver|foodId|qty|status)
    history.txt ...... Completed donations log (with date)
    rejected.txt ..... Rejected requests log (with date)
  docs/
    DSA_Complexity_Guide.md ... Algorithms + time complexity
    VIVA_GUIDE.md ............. Step-by-step viva demonstration
  Project_Report.docx ......... Full project report
  Presentation.pptx ........... Final presentation slides
  Flowchart.png ............... Program flowchart
  Architecture.png ............ System architecture diagram
  Sample_Output.txt ........... A complete verified demo run
  web-demo/ ................... Interactive dashboard demo (open index.html)
  food_system ................. Compiled binary (Linux)

HOW TO RUN (any device with a C++ compiler)
-------------------------------------------
  Windows (MinGW / Dev-C++ / Visual Studio):
    g++ -std=c++17 -Isrc -o food_system src/main.cpp
    food_system.exe
  macOS / Linux:
    g++ -std=c++17 -Isrc -o food_system src/main.cpp
    ./food_system

  No libraries to install. No database to set up. Just compile
  and run from the project folder (the program reads data/ on start
  and saves food_data.txt + requests.txt on exit; history.txt and
  rejected.txt are appended to as donations are processed).

  NOTE: run from the project root folder, NOT from inside src/,
  because data files live in data/ relative to the project root.

MENU (all 17 options)
---------------------
   1 Add Food Item .............. validated (see below)
   2 View Inventory ............. linked-list order
   3 Sort by Expiry ............. Merge Sort, O(n log n)
   4 Priority List .............. donate-first order
   5 Search by ID ............... BST + Binary Search, both agree
   6 Search by Category ......... Linear Search, O(n)
   7 View Donors & Receivers
   8 Add Donation Request ....... FIFO queue, validated
   9 Process Next Request ....... FIFO, marks Completed
  10 Undo Last Operation ........ Stack (ADD/EDIT/DELETE/DONATE all restore)
  11 View Pending Requests ...... with status column
  12 View Recent Operations ..... Stack, newest first
  13 Dashboard & Statistics ..... incl. monthly stats + wasted servings
  14 Donation History ........... completed + rejected logs
  15 Edit Food Item ............. quantity + expiry, validated
  16 Delete Food Item ........... list AND BST stay in sync
  17 Review Next Request ........ Accept / Reject the front request
  18 Find Shortest Delivery Route  Dijkstra, 6 locations
  19 View Categories ............ BST, in-order = A-Z
   0 Save & Exit

INPUT VALIDATION (v2)
---------------------
  - Quantity must be a positive number (> 0); zero/negative rejected.
  - Expiry must be a real calendar date in YYYY-MM-DD form
    (2026-13-40 and 2026-02-30 are rejected).
  - Category must be one of Cooked / Bakery / Vegetables / Fruits /
    Dairy / Grains.
  - A request is refused if the food ID does not exist, or if the
    requested quantity is more than the food available.

DONATION REQUEST LIFECYCLE (v2)
--------------------------------
  Pending -> Accepted -> Completed (processed FIFO, option 9)
  Pending -> Rejected (option 17, logged in data/rejected.txt)
  Rejected requests never count as completed donations. Request
  statuses are saved in requests.txt on exit, so Accept/Reject
  decisions survive a restart.

MONTHLY STATISTICS (v2)
-----------------------
  The dashboard (option 13) shows December 2026 totals — donations
  this month, servings saved — and food wasted (servings of expired
  items). History entries carry a [YYYY-MM-DD] date so monthly
  grouping is real, not hard-coded.

TRY THIS DEMO (2 minutes)
-------------------------
  1. Run the program — the dashboard shows 8 items, 3 pending
     requests, 35 servings already saved.
  2. Press 3 — Merge Sort lists food by expiry: Milk Packets
     (expired) first, Rice Bags (19 days left) last.
  3. Press 4 — Priority List: the most urgent food is on top.
  4. Press 5, enter 102 — BST finds Whole Wheat Bread, and
     Binary Search confirms the same result.
  5. Press 9 twice — the two oldest requests are served FIFO:
     30 bread to Edhi Shelter, 20 biryani to Dar-ul-Sukun.
  6. Press 13 — dashboard now shows 85 servings saved.
  7. Press 17 — review the next request: Accept or Reject it.
  8. Press 15 / 16 — edit or delete a food item (Undo with 10).
  9. Press 0 — data is saved to the text files.

SAMPLE DATA (dates are relative to 1 Dec 2026)
----------------------------------------------
  ID 101 Vegetable Biryani  Cooked      40  2026-12-03  Expiring Soon
  ID 102 Whole Wheat Bread  Bakery      60  2026-12-02  Expiring Soon
  ID 103 Fresh Tomatoes     Vegetables  25  2026-12-10  Fresh
  ID 104 Mango Juice Packs  Fruits      30  2026-12-15  Fresh
  ID 105 Milk Packets       Dairy       20  2026-11-29  Expired
  ID 106 Chicken Karahi     Cooked      35  2026-12-04  Expiring Soon
  ID 107 Rice Bags          Grains      50  2026-12-20  Fresh
  ID 108 Fruit Salad Cups   Fruits      15  2026-12-02  Expiring Soon

FRESHNESS RULES
---------------
  Expired ....... expiry date is before today
  Expiring Soon . 0–3 days left (donate these FIRST)
  Fresh ......... more than 3 days left

VERIFIED BEFORE DELIVERY
------------------------
  - Compiled with g++ -std=c++17 -Wall -Wextra: 0 errors, 0 warnings.
  - Scripted demo run captured in Sample_Output.txt (v2, 329 lines):
    dashboard with monthly stats, Add with invalid inputs rejected
    (bad category, zero/negative quantity, impossible dates), Edit
    (ID 103), Delete + Undo (ID 107), Review (Accept #1), Process
    FIFO (30 bread -> Edhi Shelter), Review (Reject #2), final
    dashboard (pending 1, completed 3, saved 65, rejected 1).
    Undo of a donation restores the quantity AND removes its
    history line, so counters stay truthful.
