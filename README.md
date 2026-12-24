# 🗺️ NavISB: Offline Islamabad Navigator

![C++](https://img.shields.io/badge/language-C%2B%2B-00599C)
![raylib](https://img.shields.io/badge/graphics-raylib-444444)
![No STL containers](https://img.shields.io/badge/STL%20containers-none-2e7d32)
![Offline](https://img.shields.io/badge/internet-not%20needed-c97a00)

**[Features](#features) · [Screenshots](#see-it-in-action) · [Data structures](#data-structures-and-algorithms) · [Build it](#build-and-run) · [Results](#sorting-comparison) · [Limitations](#limitations)**

A small desktop map of Islamabad that finds the shortest route between two places, reroutes around closed roads, and runs without the internet. It covers 30 places and 50 roads. Every data structure and algorithm is written from scratch in C++, with no STL containers or `sort`.

![Route, reroute, cut-off areas and city network](images/demo.gif)

## Features

| Do this | See this | Behind it |
|---|---|---|
| 📍 Click two pins | Shortest route, distance and estimated time | Dijkstra + min-heap |
| 🚧 Click a road | The road closes and the route is recalculated | BFS + Dijkstra |
| ✂️ Cut a place off | The unreachable places are listed | DFS |
| 🔎 Search a name | Its pin is marked in orange | Hash table |
| 🌐 Show City Network | Shortest set of roads that joins every place | Prim's MST |
| 📊 Sort the places | By name, category or distance, with a comparison count | Five sorting algorithms |
| 🔥 Top 5 Searched | The most searched places | Max-heap |
| 📖 Place directory | Add, remove, find and list names | AVL tree |

## See it in action

Click any item to open its screenshot.

<details>
<summary>📍 <b>Shortest route:</b> SZABIST to Faisal Mosque, 9.8 km, about 15 minutes</summary>

The route goes through Zero Point, PIMS Hospital, Centaurus Mall and F-8.

![Shortest route](images/route.png)
</details>

<details>
<summary>🚧 <b>Road closed:</b> with Faisal Avenue blocked, the same trip becomes 10.3 km</summary>

The new route goes through G-7, Blue Area and F-7.

![Rerouted](images/reroute.png)
</details>

<details>
<summary>✂️ <b>Cut-off areas:</b> two closures split the city into 3 parts</summary>

Daman-e-Koh and NUST can no longer be reached.

![Cut-off areas](images/cut-off.png)
</details>

<details>
<summary>🌐 <b>City network:</b> 29 roads, 61.4 km, connect all 30 places</summary>

![City network](images/city-network.png)
</details>

<details>
<summary>🌳 <b>AVL tree:</b> 30 place names in 6 levels</summary>

![AVL tree](images/avl-tree.png)
</details>

## Data structures and algorithms

| Area | Written from scratch | Code |
|---|---|---|
| Search and sorting | Hash table with chaining, bubble, selection, insertion, merge and quick sort, max-heap | `Module1_SearchSort/` |
| Route finding | Adjacency-list graph, min-heap, Dijkstra, Prim's MST | `Module2_RouteFinder/` |
| Directory and closures | AVL tree, three traversals, BFS, DFS | `Module3_DirectoryNetwork/` |
| Shared core | File loading, map window, buttons | `SharedCore/` |

![Module diagram](images/modules.png)

## Build and run

**Map version (Windows)**

1. Install raylib from [raylib.com](https://www.raylib.com) in the default folder, `C:\raylib`.
2. Double-click `build.bat`.
3. Run `NavISB.exe`. Keep it next to the `Data` and `Assets` folders.

**Console version (any C++ compiler, no raylib)**

```sh
g++ Console/console.cpp SharedCore/Data.cpp Module*/*.cpp \
  -I SharedCore -I Module1_SearchSort \
  -I Module2_RouteFinder -I Module3_DirectoryNetwork \
  -o navisb_console
./navisb_console
```

To add places or roads, edit `Data/locations.txt` and `Data/roads.txt`.

## Sorting comparison

Comparisons made while sorting the same 30 places:

| Algorithm | By name | By category | By distance from SZABIST |
|---|---|---|---|
| Bubble | 435 | 435 | 435 |
| Selection | 435 | 435 | 435 |
| Insertion | 171 | 220 | 243 |
| **Merge** | **101** | **98** | **107** |
| Quick | 130 | 208 | 131 |

Quick sort struggles with categories because many places share the same one, which makes the splits uneven.

## Limitations

- Road distances are approximate, and the map is a drawing that is not to scale.
- All roads are two-way, and travel time assumes 40 km/h everywhere.
- Names added to the directory do not get a pin on the map, and directory names are case-sensitive.
- Arrays have fixed sizes: 40 places, 80 roads and 12 roads per place. In the console version, listing the directory after adding more than 10 names goes past the end of its array.

## Possible improvements

- Real GPS coordinates and measured distances
- One-way roads, and a speed or traffic level for each road
- Routes with a stop on the way
- Adding places from inside the program

## About

Final project for the Data Structures and Algorithms Lab at Shaheed Zulfikar Ali Bhutto Institute of Science & Technology (SZABIST), submitted to Sir Adeel Ahmed in December 2026. The map font is [DejaVu Sans](https://dejavu-fonts.github.io).
