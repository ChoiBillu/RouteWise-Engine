# RouteWise — Time Complexity Report

CL2001 Data Structures Lab

Time complexity discussion: Sameen

## Introduction

RouteWise uses different data structures for storing records, searching parcels, scheduling deliveries and finding routes. This report explains the running time of the main operations and why each data structure is used.

## Notation

| Symbol | Meaning |
| --- | --- |
| C | Number of customers |
| P | Number of parcels |
| N | Number of pending normal requests |
| U | Number of pending urgent requests |
| h | Height of the BST |
| V | Number of locations (vertices) |
| E | Number of roads (edges) |
| H | Number of delivery history entries |

## 1. Customer and parcel management

| Operation | Time complexity |
| --- | --- |
| Dynamic array append | O(1) amortized |
| Customer search | O(C) |
| Hash table search | O(1) average, O(P) worst case |
| Hash table insertion | O(1) average amortized, O(P) worst case without resizing |

The customer and parcel arrays grow when their capacity is reached. Resizing takes linear time because existing pointers must be copied, but the average cost of appending over many insertions is constant.

Customer search uses a linear search. Parcel lookup uses a hash table with linear probing, which is usually faster because the tracking ID is used to calculate an index. Many collisions can cause a search to take linear time. Rehashing costs O(P) on average and can take O(P²) in the worst case.

These costs describe the individual structures. Registering a parcel also inserts it into the BST and AVL tree and saves the updated data.

## 2. Delivery management and undo

| Operation | Time complexity |
| --- | --- |
| Queue enqueue and dequeue | O(1) |
| Heap peek | O(1) |
| Heap insertion | O(log U) amortized |
| Heap removal | O(log U) |
| Stack push and pop | O(1) |
| Linked list append and removal from end | O(1) |
| Create or restore undo snapshot | O(N + U + 1) |
| Display delivery history | O(H) |

Normal requests use a linked queue, so inserting at the rear and removing from the front take constant time. Urgent requests use a max heap. Insertion and removal may move an entry up or down the heap, which takes logarithmic time. A heap insertion that resizes its underlying array can take linear time.

The stack itself has constant-time push and pop operations. However, undo in RouteWise also restores the saved parcel status, pending queue and heap, arrival sequence and history. Copying or restoring the pending requests is why the complete snapshot operation takes O(N + U + 1), rather than O(1).

## 3. BST and AVL tree

| Operation | BST | AVL |
| --- | --- | --- |
| Insertion | O(h), worst O(P) | O(log P) |
| Search | O(h), worst O(P) | O(log P) |
| In-order traversal | O(P) | O(P) |
| Height calculation / retrieval | O(P) | O(1) |

A BST can become skewed when tracking IDs are inserted in sorted order. Its height can reach P, making insertion and search linear in the worst case.

The AVL tree uses rotations to stay balanced, keeping its height logarithmic. Both trees take linear time to display all records in sorted order. The AVL tree stores the height of each node, while the BST calculates its height recursively.

For example, inserting eight tracking IDs in ascending order gives a BST height of 8 and an AVL height of 4 in the sample demonstration. Both contain the same eight parcels.

## 4. Graph algorithms

| Operation | Time complexity |
| --- | --- |
| BFS | O(V + E) |
| DFS | O(V + E) |
| Dijkstra's algorithm | O(V²) |
| Prim's algorithm | O(V²) |
| Display adjacency list and matrix | O(V² + E) |
| Add location | O(V), O(V²) when the matrix grows |
| Add or update road | O(degree(source) + degree(destination) + 1) |

BFS and DFS use the adjacency list, so each reachable vertex and its roads are visited once during traversal (each undirected road appears twice in the list).

Dijkstra's algorithm selects the unvisited vertex with the smallest distance using an array scan. Prim's algorithm also uses array scanning and the adjacency matrix. Both take O(V²) time in this implementation.

The ASCII visualization uses BFS to arrange vertices into layers, scans the matrix to collect roads, and searches a character grid to draw connections. Its running time also depends on the canvas size and number of roads, so it is more expensive than a normal BFS traversal. It falls back to listing connections when the map is too large to draw clearly.

## 5. File handling and memory usage

The complexities above mainly describe operations in RAM. RouteWise also saves its state to `routewise-data.txt` after successful changes. Saving rewrites the complete file, so its cost grows with the number of records, roads, requests, history entries and saved undo snapshots. The implementation also scans the adjacency matrix and resolves parcel location names when saving. It is not a constant-time operation.

The graph requires O(V² + E) storage because both an adjacency matrix and an adjacency list are maintained. The parcel indexes use O(P) space, the pending request structures use O(N + U) space, and delivery history uses O(H) space. Each undo snapshot uses O(N + U + 1) space at the time it is created, and retained snapshots accumulate until undone.

## Conclusion

Each structure has a specific purpose in RouteWise. Hashing helps with tracking lookups, the queue maintains arrival order, the heap handles urgent deliveries and the stack supports undo. AVL trees provide predictable search performance, while graph algorithms help find routes and plan a minimum-cost network.
