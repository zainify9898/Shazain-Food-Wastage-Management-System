# DSA & Time Complexity Guide — Food Wastage Management System

All complexities are for **n = number of food records** (or requests / operations).

## 1. Complete Complexity Table

| Structure / Algorithm | Operation | Time | Space | Where in code |
|---|---|---|---|---|
| Linked List (inventory) | Insert at head | O(1) | O(1) | `Inventory::add` |
| Linked List | Search by ID | O(n) | O(1) | `Inventory::findById` |
| Linked List | Delete by ID | O(n) | O(1) | `Inventory::removeById` |
| Linked List | Display all | O(n) | O(1) | `Inventory::display` |
| Queue (requests) | Enqueue | O(1) | O(1) | `DonationQueue::enqueue` |
| Queue (requests) | Dequeue | O(1) | O(1) | `DonationQueue::dequeue` |
| Queue (requests) | Peek | O(1) | O(1) | `DonationQueue::peek` |
| Stack (undo) | Push | O(1) | O(1) | `UndoStack::push` |
| Stack (undo) | Pop / Undo | O(1) | O(1) | `UndoStack::pop` |
| BST | Insert | O(log n) avg, O(n) worst | O(1) | `FoodBST::insert` |
| BST | Search by ID | O(log n) avg, O(n) worst | O(1) | `FoodBST::search` |
| BST | In-order traversal | O(n) | O(n) recursion | `FoodBST::inorder` |
| Merge Sort (expiry) | Sort | O(n log n) | O(n) | `mergeSortByExpiry` |
| Priority Sort | Sort | O(n log n) avg | O(log n) | `sortByPriority` |
| Linear Search (category) | Search | O(n) | O(1) | `searchByCategory` |
| Binary Search (ID) | Search | O(log n) | O(1) | `binarySearchById` |
| File load / save | Read / write all | O(n) | O(n) | `Storage` |

## 2. Why Each Structure Was Chosen

**Linked List for inventory** — food arrives and leaves all day, so the
collection must grow and shrink without a fixed size. Insertion at the
head is O(1): just point the new node at the old head. An array would
need shifting (O(n)) on every insert/delete.

**Queue for donation requests** — fairness. Requests are served First-In,
First-Out, so the shelter that asked first is fed first. A stack would
serve the newest request first, which is unfair.

**Stack for undo** — undo must reverse the *most recent* action first
(LIFO), exactly like Ctrl+Z. Pushing an operation is O(1); popping
(undoing) is O(1).

**BST for ID search** — the linked list finds an ID in O(n). The BST
compares the wanted ID with the node, then discards half the tree at
every step (left if smaller, right if larger): O(log n) on average.
Worst case O(n) happens only if IDs arrive already sorted and the tree
degenerates into a straight line — with 8 records this never matters,
and the report states the limitation honestly.

**Merge Sort for expiry** — expiry sorting must be stable (two foods
with the same expiry keep their relative order) and guaranteed
O(n log n) in the worst case. Quick Sort is O(n²) worst-case, so
Merge Sort is the safer teaching choice. The priority sort reuses
O(n log n) sorting with a custom score:
`score = daysLeft × 100 − quantity` — fewer days left means more
urgent; for equal urgency, the larger quantity goes first.

**Binary Search for ID** — needs the data sorted by ID first (we sort a
copy, O(n log n)), then each step halves the search range: O(log n).
The program runs BST search and Binary Search on the same ID and
prints both results, so the viva can show they agree.

## 3. Worked Example (sample data, n = 8)

Merge Sort by expiry performs about `n·log₂n = 8 × 3 = 24` comparisons.
BST search for ID 102 takes at most 3–4 comparisons (tree height ≈
log₂8 = 3) instead of up to 8 in the linked list. Priority scores
(daysLeft × 100 − quantity): Milk Packets −220 (expired, most urgent),
Bread 40, Fruit Salad Cups 85, Biryani 160, Karahi 265, Tomatoes 875,
Juice 1370, Rice 1850 — so the priority list is 105, 102, 108, 101,
106, 103, 104, 107. (Note: plain expiry order is 105, 108, 102, … —
Bread and Fruit Salad both expire in 1 day, and a stable expiry sort
keeps them in list order. The priority score breaks that tie in
Bread's favour: 60 servings at risk beat 15.) This exact order appears
in `Sample_Output.txt`.

## 4. Common Viva Questions (with short answers)

- *Why not use an array instead of a linked list?* Fixed size and O(n)
  shifting on insert/delete; the list grows dynamically with O(1) insert.
- *Why is Queue FIFO fair?* The oldest request is served first; nobody
  can jump the line.
- *Why is Stack LIFO right for undo?* The last action must be reversed
  first, otherwise the state becomes inconsistent.
- *When does BST search become O(n)?* When keys arrive sorted and the
  tree becomes a line. Fix: a self-balancing tree (AVL / Red-Black).
- *Why Merge Sort over Quick Sort here?* Stable + guaranteed O(n log n)
  worst case; Quick Sort degrades to O(n²) on sorted input.
- *Why is Binary Search faster than Linear Search?* It halves the range
  every step: log₂(8) = 3 comparisons vs up to 8.
- *Why no database?* Project requirement — text files + file handling
  are enough for 8–100 records and keep the project dependency-free.

## 5. Final Improvements (v2) — what changed and why

- **BST delete (FoodBST.h):** `remove(id)` is a standard BST delete — O(log n)
  average, O(n) worst. Leaf: drop it. One child: link the child up. Two
  children: replace with the inorder successor (smallest in the right
  subtree) and delete the successor. Delete (menu 16) removes from BOTH the
  linked list and the BST, so a deleted ID can never be found again.
- **Undo is now exact (main.cpp, option 10):** every operation stores a
  snapshot of the record BEFORE the change. ADD undo removes from list +
  BST; DELETE undo re-inserts into both; EDIT undo restores the snapshot;
  DONATE undo restores the quantity AND removes that donation's history
  line, so completed/saved counters stay truthful.
- **Request lifecycle (DonationQueue.h):** each request carries a status —
  Pending → Accepted → Completed (FIFO, option 9) or Pending → Rejected
  (option 17, logged in `data/rejected.txt`). Statuses persist in
  `requests.txt`, saved on exit. Rejected requests never enter history.txt,
  so they are never counted as completed.
- **Input validation (main.cpp):** quantity must be > 0; expiry must be a
  real calendar date (YYYY-MM-DD, leap years handled); category must be one
  of the six tracked categories; a request is refused if the food ID does
  not exist or the quantity exceeds what is available. Invalid input is
  re-asked, never stored.
- **Monthly statistics (option 13):** history entries carry a [YYYY-MM-DD]
  date, so the dashboard groups donations by month (December 2026: 2
  donations, 35 servings saved at start) and reports food wasted as the
  servings of expired items (20 servings of Milk Packets).

## 6. Delivery Routing — Graph + Dijkstra (v3)

The delivery network is a weighted undirected graph of 6 places
(University Canteen, Bakery, Restaurant, Community Center, Food Bank,
Shelter) stored as an adjacency matrix; 0 means "no direct road".
Dijkstra's algorithm finds the cheapest route: repeatedly settle the
unvisited place with the smallest known distance (greedy choice), then
relax its roads. With N = 6 the simple O(N²) version is used (no heap
needed at this size). Verified: Canteen → Shelter = 13 km via
Restaurant → Bakery → Community Center → Food Bank. Complexity O(N²);
with a binary heap it would be O((N+E) log N).

## 7. Category Index — BST keyed by name (v3)

FoodBST.h is keyed by numeric ID; CategoryBST.h is keyed by category
NAME (a string). In-order traversal prints categories alphabetically
for free, each node counting its items: Bakery 1, Cooked 2, Dairy 1,
Fruits 2, Grains 1, Vegetables 1. Insert O(log n) average. The tree is
rebuilt from the inventory on every view, so counts stay exact after
any add / edit / delete.
