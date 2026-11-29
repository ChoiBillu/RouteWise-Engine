# RouteWise

RouteWise is a console-based delivery management and route optimization system written in C++ for our CL2001 Data Structures Lab project.

Managing courier deliveries manually makes it difficult to track parcels, prioritize urgent requests and choose efficient routes. RouteWise brings these tasks together in one program using custom data structures and graph algorithms.

## Features

- Register customers and parcels using the menu.
- Track parcels using their tracking IDs.
- Process normal deliveries in FIFO order and urgent deliveries based on priority.
- View delivery history and undo recent delivery operations.
- Add locations and roads to the city network.
- Display the road network as an adjacency list, matrix or ASCII map.
- Find shortest routes and the minimum spanning tree of the network.
- Compare the performance of BST and AVL trees.
- Save and reload data using a TXT file.
- View delivery statistics and reports.

## Data structures used

| Data structure | Where we use it |
| --- | --- |
| Dynamic arrays | Storing customers and parcels |
| Hash table | Searching parcels by tracking ID using linear probing |
| Queue | Normal delivery requests (FIFO) |
| Max heap | Urgent delivery requests |
| Stack | Undoing delivery operations (LIFO) |
| Linked list | Delivery history |
| BST | Searching and displaying parcels in sorted order |
| AVL tree | Balanced parcel searching and comparison with BST |
| Weighted graph | Representing locations and roads |

The graph uses both an adjacency list and an adjacency matrix. BFS and DFS are used for traversal, Dijkstra's algorithm finds the shortest route, and Prim's algorithm finds the minimum spanning tree.

All data structures are implemented from scratch without STL containers or algorithms. The only standard headers used are `<iostream>`, `<string>` and `<fstream>`.

## Project files

| File | Purpose |
| --- | --- |
| `main.cpp` | Starts the program |
| `records.h`, `records.cpp` | Customer records, parcel records and hashing |
| `linear.h`, `linear.cpp` | Queue, stack, heap and linked list |
| `trees.h`, `trees.cpp` | BST and AVL tree |
| `graph.h`, `graph.cpp` | Road network, graph algorithms and ASCII visualization |
| `routewise.h`, `routewise.cpp` | Menus and delivery management |
| `storage.cpp` | Reading and writing saved data |

## How to run

A C++11 or newer compiler is required. Open a terminal in the folder containing the source files.

**Windows (MinGW):**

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

The time complexity of the main data structures and algorithms is explained in [Time Complexity Report](TIME_COMPLEXITY.md).

## Demo and testing

The `tests` folder contains sample inputs, captured outputs and test results for the main delivery workflow and file persistence. The demo registers sample records, processes deliveries, restarts the program and checks that saved data can still be accessed.

For a fresh demo, use a working directory without an existing `routewise-data.txt` file. The sample inputs are in `tests/demo-input.txt` and `tests/restart-input.txt`.

## Team members and contributions

| Member | Module responsibilities | Other contributions |
| --- | --- | --- |
| Bilal | System integration, menu, city network, BFS, DFS, Dijkstra and Prim | Initial implementation, sample dataset, project summary, documentation, persistent file storage, ASCII network visualization and delivery statistics |
| Sameen | Customer and parcel records, hashing, BST and AVL trees | Time complexity discussion |
| Haroon | Normal and urgent delivery requests, queue, heap, delivery history and undo stack | System testing and live demonstration (assigned responsibilities) |

The module responsibilities above describe the division of work for review, testing and presentation. They do not imply that each member originally wrote the assigned modules.
