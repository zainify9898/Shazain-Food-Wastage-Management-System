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
  BST ............ Search food by ID in O(log n) — FoodBST.h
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
    Algorithms.h ..... Merge sort, priority sort, linear + binary search,
                       date maths, freshness labels
    Storage.h ........ Text-file load / save (no SQL, no database)
  data/
    food_data.txt .... 8 food records (id|name|category|qty|expiry|donor|status)
    donors.txt ....... 8 donors (name|type|city)
    receivers.txt .... 5 receivers (name|type|city)
    requests.txt ..... 3 pending requests (reqId|receiver|foodId|qty)
    history.txt ...... Completed donations log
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
  and saves food_data.txt + history.txt on exit).

  NOTE: run from the project root folder, NOT from inside src/,
  because data files live in data/ relative to the project root.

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
  7. Press 0 — data is saved to the text files.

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
  - Scripted demo run captured in Sample_Output.txt:
    merge sort order, priority order, BST + binary search agreement,
    FIFO donation of 30 + 20 servings, dashboard 35 -> 85 saved.
