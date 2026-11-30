# VIVA DEMONSTRATION GUIDE — Food Wastage Management System

Total demo time: **5–7 minutes**. Run the program from the project root:
`g++ -std=c++17 -Isrc -o food_system src/main.cpp && ./food_system`

## Minute 0–1 — The idea (30 seconds)
"Surplus food from restaurants expires every day while shelters go
hungry. This system connects donors to receivers, and it donates the
food that expires soonest first — automatically."

## Minute 1–2 — Dashboard (press 13)
Point at the numbers: 8 items, 8 available, 3 pending requests,
2 completed, 35 servings saved, 4 expiring soon, 1 expired.
Say: "The dashboard is computed live from the linked list, the queue
and the history file — nothing is hard-coded."

## Minute 2–3 — Linked List + Merge Sort (press 2, then 3)
- Press **2**: "Inventory is a singly linked list. Insert is O(1),
  display is O(n)."
- Press **3**: "Merge Sort by expiry, O(n log n). Milk Packets
  (expired) comes first, Rice Bags (19 days) last. The sort is
  stable — equal expiries keep their order."

## Minute 3–4 — Priority + BST + Binary Search (press 4, then 5)
- Press **4**: "Priority score = days-left × 100 − quantity. The
  expired milk is most urgent, so it is rank 1."
- Press **5**, enter **102**: "BST search found Whole Wheat Bread in
  O(log n). Binary Search on the ID-sorted copy agrees — same item,
  position 1. Two different algorithms, one answer."

## Minute 4–5 — Queue + Stack (press 9, 9, then 10, 12)
- Press **9** twice: "Queue is FIFO — the oldest request is served
  first. 30 bread to Edhi Shelter, then 20 biryani to Dar-ul-Sukun.
  The donations are appended to history.txt."
- Press **13**: "Saved food is now 85 servings (35 + 30 + 20)."
- Press **12**: "Every action is pushed on the undo stack."
- Press **10**: "Undo pops the most recent operation — LIFO, like
  Ctrl+Z."

## Minute 5–6 — Category search + file handling (press 6, then 0)
- Press **6**, enter **Fruits**: "Linear search, O(n) — it scans
  every record and returns both fruit items."
- Press **0**: "On exit the inventory is written back to
  food_data.txt. Open the file and show the updated quantities —
  bread is now 30, biryani is now 20. That is the file handling."

## Minute 6–7 — Web demo (if asked for the dashboard visuals)
Open `web-demo/index.html` (or the Vercel link): animated counters,
category chart, expiry countdown with Fresh / Expiring Soon / Expired
colours, donor → receiver map with green routes, and the workflow
animation Donor → Register → Request → Receiver.

## If the teacher asks "what would you improve?"
1. Self-balancing BST (AVL) so search stays O(log n) even for sorted IDs.
2. A hash map from food ID to node for O(1) lookup alongside the list.
3. A min-heap keyed by expiry instead of re-sorting for the priority list.
4. Multi-user support with a real database (out of scope for this project).

## Files to keep open during the viva
- `src/main.cpp` (menu + dashboard)
- `src/Inventory.h`, `src/FoodBST.h`, `src/Algorithms.h` (the DSA)
- `data/food_data.txt` (before/after quantities)
- `Sample_Output.txt` (the verified demo run)
- `docs/DSA_Complexity_Guide.md` (complexity table)
