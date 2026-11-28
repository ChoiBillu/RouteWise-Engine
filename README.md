# RouteWise: Smart Delivery and Route Optimization System

Console-based C++ application for CL2001 Data Structures Lab. RouteWise manages courier customers, parcels, pending requests, delivery history, tracking lookups and city route planning in one integrated application.

## Build and run

Extract the project and open a terminal inside the `RouteWise` folder. A C++11 or newer compiler is required.

```sh
g++ *.cpp -o routewise
./routewise
```

On Windows with MinGW g++:

```powershell
g++ *.cpp -o routewise.exe
.\routewise.exe
```

Visual Studio 2015 or later: create an empty C++ console project, add the seven `.cpp` and five `.h` files (including the new `storage.cpp`) from the project root, disable precompiled headers if enabled, then build and run.

For strict compiler warnings:

```sh
g++ -std=c++11 -Wall -Wextra -Wpedantic -Werror *.cpp -o routewise
```

Only `<iostream>`, `<string>` and `<fstream>` are used as standard library headers. All required data structures and algorithms are implemented manually. No STL containers or algorithms are used. Data structures operate in RAM; a plain-text file preserves their state between program runs.

## Source organization

| File | Responsibility |
| --- | --- |
| `main.cpp` | Application entry point |
| `records.h`, `records.cpp` | Dynamic customer/parcel storage and linear-probing hash table |
| `linear.h`, `linear.cpp` | Custom queue, stack, max heap, doubly linked history, and undo snapshots |
| `trees.h`, `trees.cpp` | BST and AVL trees, in-order traversal, search, height and rotations |
| `graph.h`, `graph.cpp` | Dynamic weighted graph, adjacency list/matrix, BFS, DFS, Dijkstra and Prim |
| `routewise.h`, `routewise.cpp` | Integrated menu, workflow, validation, statistics and default city network initialization |
| `storage.cpp` | TXT file loading, saving, validation and reconstruction of the custom data structures |

Queue and Stack templates are custom linked structures, not STL classes. `Records` owns the customer and parcel allocations. Other structures reference the same parcel objects without owning them, ensuring tracking records stay consistent when parcel status changes. The system frees snapshots on undo or destruction and releases graph, index and queue memory through destructors. Owning classes disallow shallow copying.

## Main menu

1. Register Customer
2. Register Parcel
3. Search Parcel
4. Add Normal Delivery Request
5. Add Urgent Delivery Request
6. Process Next Delivery
7. Mark Parcel as Delivered
8. Undo Last Operation
9. Display Pending Deliveries
10. Display Parcel Records
11. Display City Network
12. BFS Network Traversal
13. DFS Network Traversal
14. Find Shortest Delivery Route
15. Generate Minimum Delivery Network
16. Compare BST and AVL Performance
17. Display System Statistics
18. Exit

Option 10 lets the user select BST in-order, AVL in-order or registration-order display. Option 11 displays the graph and opens a submenu for adding locations, adding/updating roads, redisplaying both representations, or returning. Option 16 shows node counts, heights (in nodes), and optionally search comparison counts. Option 17 includes the chronological history list.

## Delivery workflow and undo

Register a customer, then register a parcel using that customer's ID and the IDs of its source and destination. Registration creates a parcel with status `Registered`. Schedule it via option 4 or 5. Normal requests use priority 1 and are processed FIFO. Urgent requests accept priorities 1 through 5, with 5 highest; ties use the earliest arrival sequence. Urgent requests always precede normal requests.

Processing changes the next parcel to `Dispatched`, displays its shortest route and adds a history entry. An unreachable destination blocks dispatch without changing any state or skipping ahead in the queue. Option 7 changes only a dispatched parcel to `Delivered` and appends a second history entry. A parcel cannot be scheduled twice or marked delivered prematurely.

Before each successful scheduling, dispatch or delivery status change, an undo snapshot stores the affected parcel's status and priority, both pending request sequences (including the exact heap array order), the arrival counter and the history length. Undo restores these values and removes appended history entries. Multiple undo operations work in LIFO order. Registration and graph editing are not status changes and are not undone. Snapshot arrays hold non-owning references to parcel records that remain alive for the entire session. Undo snapshots are saved using tracking IDs rather than memory addresses, so the undo stack remains usable after a restart.

## Persistent file storage

On the first run, RouteWise initializes only the existing eight locations and thirteen roads. There are no preloaded customers, parcels or pending delivery requests. All customer and parcel records must be registered through the menu. The program automatically creates `routewise-data.txt` in its current working directory (the location from which it is launched, which may differ from the source folder in an IDE).

The save file contains named sections in the following order:

| Section | Contents |
| --- | --- |
| `ROUTEWISE 1` | File format version |
| `NEXT_SEQUENCE` | Next request arrival number |
| `LOCATIONS` | Location count and names in index order |
| `ROADS` | Road count, zero-based source/destination indexes and weights |
| `CUSTOMERS` | Customer count; ID, name, phone and address on separate lines |
| `PARCELS` | Parcel count; tracking ID, customer ID, zero-based source/destination, weight, priority and status |
| `NORMAL` | Queue entries in exact FIFO order: tracking ID, priority, arrival sequence |
| `URGENT` | Heap entries in exact internal array order, with the same three fields |
| `HISTORY` | Chronological tracking IDs and dispatch/delivery statuses |
| `UNDO` | Snapshots from oldest to newest; prior parcel state, counters and both pending request arrays |
| `END` | End marker |

`openStorage()` uses `ifstream` to open the existing file. If no file can be opened, the default network is initialized and an initial save is attempted. `loadData()` rebuilds the graph first, then customers and parcels using the existing registration methods, which recreate the hash table, BST and AVL indexes. Requests and undo snapshots resolve tracking IDs to newly allocated parcel pointers. Raw addresses are never written to disk. The heap is restored in its saved internal order. `ofstream` in `saveData()` rewrites the complete file after each successful customer registration, parcel registration, scheduling, dispatch, delivery, undo, location addition or road edit. If writing fails, the program warns the user and retries on normal exit. Read-only operations do not rewrite an existing valid file.

To demonstrate persistence, register a customer and parcel, select option 18, restart the application from the same working directory, and search for the tracking ID using option 3. The parcel will still be present. Option 17 also shows restored counts and history. Option 8 can reverse the previous status change even across a restart.

To reset the system, close RouteWise and rename or delete `routewise-data.txt`. A fresh launch recreates the default city network with empty customer and parcel storage. Keep a backup if the data matters. A readable but invalid or incomplete save file causes startup to stop without overwriting it. The implementation is intended for one running instance at a time; it uses a direct file rewrite rather than atomic replacement, so a power loss during writing can damage the save file. The TXT file contains unencrypted personal information; do not publish real customer records. The `.gitignore` excludes runtime saves and IDE caches.

## Default city network

The original city network is retained, with eight locations and thirteen undirected roads. All road distances are positive integers in kilometres. The demonstration inputs register fictional customers and parcels via the menu instead of hardcoding them.

Location IDs: 1 Warehouse, 2 City Center, 3 University, 4 Hospital, 5 Airport, 6 Railway Station, 7 Industrial Area, 8 Residential Area.

| Road endpoints (IDs) | Distance (km) |
| --- | ---: |
| 1–2 | 5 |
| 1–7 | 8 |
| 1–6 | 10 |
| 2–3 | 6 |
| 2–4 | 4 |
| 2–6 | 3 |
| 3–5 | 7 |
| 3–8 | 5 |
| 4–8 | 4 |
| 4–5 | 12 |
| 5–7 | 14 |
| 6–7 | 6 |
| 7–8 | 9 |

Road updates change both graph representations and do not create duplicate edges. The adjacency matrix uses zero for no road. Disconnected networks correctly report that a spanning tree does not exist.

## Demo

Run the two demo inputs consecutively in a fresh working directory (without an existing `routewise-data.txt`). For example, from the project root on Linux:

```sh
mkdir -p demo-run
cd demo-run
../routewise < ../tests/demo-input.txt
../routewise < ../tests/restart-input.txt
```

The first run registers one fictional customer and eight parcels, schedules six deliveries, dispatches and delivers parcel 1004, and exits. The second run reloads the data, searches the delivered parcel, undoes delivery and dispatch, checks pending order and runs the graph/tree algorithms. Captured outputs are in `tests/demo-output.txt` and `tests/restart-output.txt`.

| Operation | Expected result |
| --- | --- |
| First run starts | 0 customers, 0 parcels, 8 locations, 13 roads |
| Display Pending Deliveries after scheduling | Urgent: 1004, 1005, 1003; normal: 1001, 1002, 1006 |
| Process Next Delivery | Parcel 1004 dispatched first |
| Mark Parcel as Delivered | Parcel 1004 delivered |
| Restart and Search Parcel 1004 | Delivered parcel found, customer details restored |
| Undo twice after restart | 1004 returns to Pending Urgent with arrival sequence 4; history returns to empty |
| Shortest route (14), source 1, destination 5 | Warehouse -> City Center -> University -> Airport, 18 km |
| Minimum Delivery Network (15) | 7 selected roads, total 34 km |
| Compare BST and AVL (16), ID 1008 | Both have 8 nodes; heights 8 and 4; search comparisons 8 and 4 |

## Time complexity

Let P = parcel count, C = customer count, N = normal pending requests, U = urgent pending requests, V = locations, E = undirected roads, H = history entries, and h = BST height. These bounds treat tracking IDs and bounded-size strings as constant-size values.

| Operation | Time complexity |
| --- | --- |
| Customer lookup | O(C) |
| Dynamic array append | O(1) amortized, O(P) or O(C) on resize |
| Hash lookup / insertion | O(1) average/amortized under ordinary key distribution, O(P) worst case; a rehash can be O(P²) for pathological collisions |
| BST insert / search | O(h), worst O(P) |
| AVL insert / search | O(log P) |
| Tree in-order traversal | O(P) |
| BST height calculation / AVL height retrieval | O(P) / O(1) |
| Queue enqueue / dequeue | O(1) |
| Heap peek / push / pop | O(1) / O(log U) amortized / O(log U); push may resize in O(U) |
| History append / remove last | O(1) |
| Save snapshot / undo | O(N + U + 1), including restoring both queues and one possible history entry |
| Integrated request scheduling | O(N + U + 1) average including snapshot, plus hash lookup and heap work for urgent requests |
| Dispatch | O(V² + E + N + U + 1) including Dijkstra and snapshot |
| Display pending | O(N + U log(U + 1) + 1) |
| BFS / DFS | O(V + E) |
| Dijkstra (array minimum selection) | O(V² + E), simplified O(V²) for a simple graph |
| Prim (matrix implementation) | O(V²) |
| Add location | O(V) for duplicate-name check, O(V²) when matrix grows |
| Add or update road | O(degree(source) + degree(destination) + 1) |
| Display network | O(V² + E) |
| Statistics and history display | O(P + H) |

Graph storage is O(V² + E), with O(V) auxiliary space per traversal, shortest path or MST. Parcel indexes use O(P) space. Pending structures use O(N + U) space and history uses O(H). Undo snapshots intentionally favor straightforward exact restoration over space efficiency: each snapshot takes O(N + U + 1) space at creation, and retained snapshots accumulate until undone. Snapshots are also persisted across application runs.

The operation costs above refer to the in-memory algorithms, excluding autosave. Let S be the total count of pending request entries across all retained snapshots and K the number of snapshots. A complete save takes O(V² + PV + C + P + N + U + H + K + S), excluding the cost of writing variable-length strings and filesystem I/O. It uses O(N + U + K) temporary pointer/entry storage. Disk space is O(V + E + C + P + N + U + H + K + S) for bounded-size fields. Loading rebuilds the indexes and checks request integrity; duplicate checking within each saved request list uses a nested loop, so validation can be quadratic in the length of a request list. These costs are in addition to the core data structures' own insertion and resizing costs.

## Verification

The updated source was built using g++ with C++11, strict warnings, and separately AddressSanitizer and UndefinedBehaviorSanitizer. The persistence test scenarios and results are recorded in `tests/test-results.txt`. The two demo inputs and captured outputs are included for manual reproduction. Sanitizer testing is not a proof of correctness for all possible workloads.

To prepare the final course submission, run the demo, capture screenshots of the actual console for the report/repository, and publish the project in your own GitHub repository as required by the assignment. This package does not publish anything to GitHub.
