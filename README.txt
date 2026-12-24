NavISB - Offline Islamabad Navigator
Data Structures and Algorithms (Lab) - Final Project
====================================================

FOLDERS
-------
Module1_SearchSort               Module 1
    SearchSort.h / .cpp          Hash Table, 5 sorting algorithms, Max-Heap

Module2_RouteFinder              Module 2
    RouteFinder.h / .cpp         Graph, Min-Heap, Dijkstra, Prim (MST)

Module3_DirectoryNetwork         Module 3
    DirectoryNetwork.h / .cpp    AVL Tree, traversals, BFS, DFS

SharedCore                       Shared by all modules
    main.cpp                     The window, the map and the buttons (raylib)
    Data.h / Data.cpp            Places and roads, loaded from the text files

Data                             The map data
    locations.txt                30 places:  id  x  y  category  name
    roads.txt                    50 roads :  from  to  km  road name

Assets                           Files used by the window
    map.png                      Background map (drawn for this project, not to scale)
    font.ttf                     Text font (DejaVu Sans, a free font)

Console                          Extra: text-menu version, no graphics needed
    console.cpp

build.bat                        Builds both versions on Windows
README.txt                       This file

No STL containers or algorithms are used (no vector, map, queue, sort ...).
Only string, file reading and cout come from the standard library.

HOW TO BUILD ON WINDOWS
-----------------------
1. Download the raylib Windows installer from https://www.raylib.com
   and install it in the default folder C:\raylib
2. Double-click build.bat in this folder. It creates NavISB.exe here.
3. Double-click NavISB.exe.

NavISB.exe must stay next to the Data and Assets folders, because it reads
its files from them. raylib is built into NavISB.exe, so the exe runs on a
PC without raylib. To run it on another PC, copy these three things together:
    NavISB.exe     Data     Assets

Do not use the Run button of the editor on main.cpp. The project has five
code files in different folders and they must be built together (build.bat
does this).

The console version (NavISB_console.exe) is built by build.bat too. It needs
only the Data folder and works with any C++ compiler.

HOW TO USE THE MAP VERSION
--------------------------
The window can be resized or maximized; everything grows with it.

ON THE MAP
Click a pin              first click = start (green), second click = destination (red).
                         The shortest route is drawn in blue (Dijkstra).
Click a road             blocks it (red). Click again to open it. The route is found
                         again. Places that are cut off turn gray (BFS / DFS).

FIND A PLACE
Type a name, then        finds the place with the Hash Table and marks its pin
Search on Map / Enter    with an orange ring.

PLACE DIRECTORY (uses the typed name)
Add Name                 adds the name to the directory (AVL tree insert).
Remove Name              removes it (AVL tree delete).
Is It Listed?            checks if it is in the directory (AVL tree search).
Show A-Z / Preorder /    lists the directory with the three tree traversals
Postorder                (Inorder gives A-Z).

LISTS OF PLACES
Sort A-Z                 all places by name, with the chosen sorting method.
Sort by Category         all places grouped by category.
Nearest to Start         click a pin first; lists places by straight-line distance
                         (always Merge Sort, or Quick Sort if Quick is selected).
Sorting method: ...      changes the algorithm (Bubble, Selection, Insertion, Merge, Quick).
Top 5 Searched           the most searched places (Max-Heap).

ROADS
Show City Network        shows the shortest set of roads that joins every place (Prim, MST).
Show Cut-off Areas       lists the places in every cut-off part of the city (DFS).
Reset Everything         clears the selection and opens all roads.

Move the mouse over any button to see what it does (bottom of the side panel).

NOTE ABOUT THE DATA
-------------------
Distances are approximate and the map is a simple drawing, not a real GPS map.
