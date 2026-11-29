# RouteWise - Smart Delivery Route Optimization System

RouteWise is a C++ console program for a parcel delivery company. It stores customers and parcels, handles normal and urgent deliveries, keeps a delivery history with undo, and uses a city map to find routes.

All data structures are written by hand. No STL containers (vector, map, queue) are used.

## Team Members

| No. | Name | Roll No. |
|---|---|---|
| 1 | Ahmad Waqas | 25F-0765 |
| 2 | Zeeshan Ali | 25F-0668 |
| 3 | Ibtisam Sawal | 25F-0731 |

**Instructor:** Rohan Farooq

## Problem Description

A delivery company needs a system that can:

- store customers and parcels and find a parcel quickly by its tracking ID
- deliver normal requests in order, and urgent requests first
- keep a delivery history and undo the last step
- keep a map of locations and roads, find the shortest route, and find the cheapest roads that connect all places

## Data Structures Used

| Part | Data structure / algorithm | Used for |
|---|---|---|
| Customers | Linked list | Storing customers |
| Parcels | Hash table | Fast search by tracking ID |
| Normal requests | Queue | First come, first served |
| Urgent requests | Max heap | Highest priority first |
| History | Doubly linked list | Showing history forward and backward |
| Undo | Stack | Undoing the last operation |
| Parcel search | BST and AVL tree | Comparing search speed |
| City map | Graph (adjacency list and matrix) | Locations and roads |
| Reachability | BFS and DFS | Checking if a place can be reached |
| Shortest route | Dijkstra | Shortest distance between two places |
| Road planning | Prim (minimum spanning tree) | Cheapest roads that connect all places |

## Major Features

1. Register customer
2. Register parcel
3. Search parcel
4. Add normal delivery request
5. Add urgent delivery request
6. Process next delivery
7. Display delivery history
8. Undo last operation
9. Display pending deliveries
10. Display parcel records
11. Display city network
12. BFS traversal
13. DFS traversal
14. Find shortest route
15. Generate minimum network (Prim)
16. Compare BST and AVL
17. System statistics
18. Mark parcel as delivered
19. Add location
20. Add road
21. Display customers

A parcel goes from PENDING to PROCESSED (option 6) to DELIVERED (option 18). Urgent requests are always processed before normal ones.

## Project Files

- `main.cpp` - menu and main program
- `CustomerParcel` - customer list and parcel hash table
- `DispatchManager` - queue and max heap
- `HistoryUndo` - history list and undo stack
- `ParcelTrees` - BST and AVL tree
- `CityNetwork` - city graph and file loading
- `NetworkExploration` - BFS and DFS
- `ShortestRoute` - Dijkstra
- `NetworkPlanning` - Prim
- `Location.txt` - sample city data

## Build and Run

You need a C++ compiler such as g++. Open a terminal in the project folder and run:

```
g++ -std=c++17 -O2 main.cpp -o main
.\main
```

On Linux or Mac, use `./main` to run.

Notes:

- `main.cpp` already includes the other `.cpp` files, so compile only `main.cpp`. Do not use `g++ *.cpp`.
- Keep `Location.txt` in the same folder as the program.

## Sample Data File

`Location.txt` is loaded when the program starts. `L` is a location and `R` is a road with its distance in km:

```
L|Warehouse
L|City Center
L|University
L|Hospital
L|Airport
L|Railway Station
L|Industrial Area
L|Residential Area
R|Warehouse|City Center|5
R|Warehouse|Industrial Area|8
R|City Center|University|3
R|City Center|Hospital|4
R|University|Airport|7
R|Hospital|Railway Station|6
R|Railway Station|Airport|5
R|Industrial Area|Residential Area|4
R|Residential Area|Hospital|9
R|City Center|Railway Station|10
```

## Sample Run

1. Option 1: register a customer
2. Option 2: register parcel 101 (priority 5) and parcel 102 (priority 9)
3. Option 4 for parcel 101 and option 5 for parcel 102
4. Option 6 twice: parcel 102 (urgent) is processed first, then parcel 101
5. Option 14 from `Warehouse` to `Airport` gives:

```
Route: Warehouse -> City Center -> University -> Airport
Total distance: 15 km
```

## Screenshots

| Feature | Screenshot |
|---|---|
| Main menu | ![Main menu](screenshots/menu.png) |
| Register customer and parcel | ![Register](screenshots/register.png) |
| Urgent and normal processing | ![Dispatch](screenshots/dispatch.png) |
| History and undo | ![History and undo](screenshots/history_undo.png) |
| City network | ![City network](screenshots/city_network.png) |
| BFS and DFS | ![BFS and DFS](screenshots/bfs_dfs.png) |
| Shortest route | ![Shortest route](screenshots/shortest_route.png) |
| Minimum network (Prim) | ![Prim](screenshots/prim.png) |
| BST and AVL comparison | ![BST and AVL](screenshots/bst_avl.png) |

## Time Complexity

n = number of items, V = number of locations, E = number of roads.

| Operation | Structure | Time |
|---|---|---|
| Add / find customer | Linked list | O(n) |
| Insert / search parcel | Hash table | O(1) average, O(n) worst |
| Add / take normal request | Queue | O(1) |
| Add / take urgent request | Max heap | O(log n) |
| Add history record / undo | Doubly linked list, stack | O(1) |
| Display history | Doubly linked list | O(n) |
| Insert / search | BST | O(log n) average, O(n) worst |
| Insert / search | AVL tree | O(log n) |
| Add location / add road | Graph | O(V) |
| BFS / DFS | Adjacency list | O(V + E) |
| Shortest route | Dijkstra | O(V^2) |
| Minimum network | Prim | O(V^2) |

A BST can become a long chain if parcels are added in sorted order, so searching can take O(n) steps. An AVL tree balances itself, so its height stays about log n. Option 16 shows this difference.
