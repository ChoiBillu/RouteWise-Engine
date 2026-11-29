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

**Linux:**

```bash
g++ *.cpp -o routewise
./routewise
```

For Visual Studio, create an empty C++ console project and add all the `.cpp` and `.h` files. Disable precompiled headers if enabled, then build and run.

## How the system works

1. Register a customer and then register a parcel using their customer ID.
2. Add the parcel to the normal or urgent delivery queue.
3. Process the next delivery. Urgent requests are handled first, with earlier arrivals breaking priority ties. The program calculates the shortest route to the destination.
4. Mark the dispatched parcel as delivered.
5. View the delivery history or undo the last scheduling, dispatch or delivery operation if needed.

The program starts with 8 locations and 13 roads. Customers and parcels are not preloaded and must be entered through the menu.

For example, finding the shortest route from the Warehouse to the Airport gives:

```text
Warehouse -> City Center -> University -> Airport
Total Distance: 18 km
```

The default network's minimum spanning tree has 7 roads with a total distance of 34 km.

To view the ASCII road network, select option 11 from the main menu, then option 4 from the network submenu. The display updates when locations or roads are added or changed.

## File handling

The program automatically creates `routewise-data.txt` in the working directory. It saves customers, parcels, parcel statuses, pending requests, delivery history, undo operations and the road network whenever data changes.

When the program runs again, it reads the file and rebuilds the data structures. To start fresh, close the program and delete `routewise-data.txt`.

The file contains plain-text data, so avoid uploading real customer records to GitHub.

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
