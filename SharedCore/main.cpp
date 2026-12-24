// main.cpp - SHARED CORE: the window, the map and the buttons (uses raylib).
// All DSA work is done inside the three modules. This file only calls them
// and shows the results.
#include "raylib.h"
#include "SearchSort.h"
#include "RouteFinder.h"
#include "DirectoryNetwork.h"

// The screen is designed for this size (a widescreen shape) and is then
// enlarged to fit the real window.
const int SCREEN_W = 1320, SCREEN_H = 690;

// ---------------- what the program remembers ----------------
int startPlace = -1;                 // green pin  (-1 = nothing selected)
int endPlace = -1;                   // red pin
int foundPlace = -1;                 // search result (orange ring)

int path[MAXP], pathRoads[MAXP];     // the route being shown
int pathLength = 0;

bool showMST = false;                // is the city network (green) shown?
int part[MAXP];                      // part number of every place (1 = main city)
int algo = 0;                        // chosen sorting algorithm

string typed = "";                   // text in the search box
string message = "Click a pin to choose the start point.";
string hint = "";                    // explains the button under the mouse
string listTitle = "";               // the list in the side panel
string lines[100];
int lineCount = 0;

string algoNames[5] = {"Bubble", "Selection", "Insertion", "Merge", "Quick"};
string orderNames[3] = {"Inorder (A-Z)", "Preorder", "Postorder"};

Font font;                           // the text font (Assets/font.ttf)
Vector2 mouse;                       // mouse position on our designed screen

// ---------------- small drawing helpers ----------------
// Screen position of a pin.
Vector2 pos(int p) {
    Vector2 v = {(float)places[p].x, (float)places[p].y};
    return v;
}

// Writes text on the screen.
void drawText(string text, int x, int y, int size, Color color) {
    Vector2 where = {(float)x, (float)y};
    DrawTextEx(font, text.c_str(), where, size, 0, color);
}

// Draws a button. Returns true if it was clicked.
// 'help' is shown at the bottom of the panel while the mouse is on the button.
bool button(int x, int y, int w, string label, string help) {
    Rectangle box = {(float)x, (float)y, (float)w, 28};
    bool inside = CheckCollisionPointRec(mouse, box);
    if (inside) hint = help;
    if (inside) DrawRectangleRec(box, SKYBLUE);
    else        DrawRectangleRec(box, LIGHTGRAY);
    drawText(label, x + 8, y + 7, 14, BLACK);
    return inside && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// ---------------- actions (each one calls a module) ----------------
// Finds and shows the shortest route between the two selected pins.
void findRoute() {
    pathLength = 0;
    if (startPlace == -1 || endPlace == -1) return;

    if (!isReachable(startPlace, endPlace)) {                     // Module 3: BFS
        message = "No route: " + places[endPlace].name + " is cut off by blocked roads.";
        return;
    }

    float km = getRoute(startPlace, endPlace, path, pathRoads, pathLength);   // Module 2: Dijkstra
    int minutes = km / 40 * 60 + 0.5;                             // at 40 km/h
    listTitle = TextFormat("Route: %.1f km, about %d minutes", km, minutes);
    lineCount = pathLength;
    for (int i = 0; i < pathLength; i++) {
        lines[i] = places[path[i]].name;
        if (i < pathLength - 1)
            lines[i] = lines[i] + "  (take " + roads[pathRoads[i]].name + ")";
    }
}

// Shows the places sorted by: 0 = name, 1 = category, 2 = distance.
void showSorted(int key) {
    int use = algo;
    if (key == 2 && algo < 3) use = 3;                            // distance: Merge or Quick Sort only

    int order[MAXP];
    sortPlaces(order, key, use, startPlace);                      // Module 1: sorting
    listTitle = TextFormat("%s Sort used %d comparisons", algoNames[use].c_str(), comparisons);
    lineCount = placeCount;
    for (int i = 0; i < placeCount; i++) {
        int p = order[i];
        if (key == 0) lines[i] = places[p].name;
        if (key == 1) lines[i] = places[p].category + " - " + places[p].name;
        if (key == 2) lines[i] = TextFormat("%s (%.1f km)", places[p].name.c_str(), straightKm(startPlace, p));
    }
}

// Shows the five most searched places.
void showTop5() {
    int top[5];
    lineCount = topSearched(top);                                 // Module 1: Max-Heap
    listTitle = "Top 5 most searched places";
    for (int i = 0; i < lineCount; i++)
        lines[i] = TextFormat("%d. %s (%d searches)", i + 1, places[top[i]].name.c_str(), places[top[i]].searches);
}

// Shows the directory: 0 = Inorder, 1 = Preorder, 2 = Postorder.
void showDirectory(int order) {
    lineCount = listDirectory(lines, order);                      // Module 3: AVL tree
    listTitle = "Directory - " + orderNames[order];
}

// Shows which places are cut off from the main city.
void showParts() {
    int parts = countParts(part);                                 // Module 3: DFS
    int mainCity = 0;
    for (int i = 0; i < placeCount; i++)
        if (part[i] == 1) mainCity++;

    listTitle = TextFormat("The city is in %d part(s)", parts);
    lines[0] = TextFormat("Part 1: %d places (main city)", mainCity);
    lineCount = 1;
    for (int k = 2; k <= parts; k++)
        for (int i = 0; i < placeCount; i++)
            if (part[i] == k) {
                lines[lineCount] = TextFormat("Part %d: %s", k, places[i].name.c_str());
                lineCount++;
            }
}

// Clears the selection and opens all roads again.
void resetAll() {
    startPlace = -1;
    endPlace = -1;
    foundPlace = -1;
    pathLength = 0;
    lineCount = 0;
    showMST = false;
    listTitle = "";
    typed = "";
    for (int r = 0; r < roadCount; r++)
        roads[r].blocked = false;
    countParts(part);
    message = "Click a pin to choose the start point.";
}

// ---------------- mouse click on the map ----------------
void clickOnMap() {
    // Which pin or road is under the mouse?
    int pin = -1, road = -1;
    for (int i = 0; i < placeCount; i++)
        if (CheckCollisionPointCircle(mouse, pos(i), 9)) pin = i;
    for (int r = 0; r < roadCount; r++)
        if (CheckCollisionPointLine(mouse, pos(roads[r].from), pos(roads[r].to), 4)) road = r;

    if (pin != -1 && (startPlace == -1 || endPlace != -1)) {
        // first click: this pin is the start
        startPlace = pin;
        endPlace = -1;
        pathLength = 0;
        message = "Start: " + places[pin].name + ". Now click the destination pin.";
    } else if (pin != -1) {
        // second click: this pin is the destination
        endPlace = pin;
        message = "Shortest route from " + places[startPlace].name + " to " + places[endPlace].name + ".";
        findRoute();
    } else if (road != -1) {
        // click on a road: block it, or open it again
        blockRoad(road);                                          // Module 3
        int parts = countParts(part);                             // Module 3: DFS
        if (roads[road].blocked) message = roads[road].name + " is now BLOCKED.";
        else                     message = roads[road].name + " is open again.";
        findRoute();                                              // find a way around it
        if (parts > 1) showParts();
    }
}

// ---------------- drawing the map ----------------
void drawMap(Texture2D map) {
    DrawTexture(map, 0, 0, WHITE);

    // all roads (blocked roads are red)
    for (int r = 0; r < roadCount; r++) {
        if (roads[r].blocked) DrawLineEx(pos(roads[r].from), pos(roads[r].to), 3, RED);
        else                  DrawLineEx(pos(roads[r].from), pos(roads[r].to), 2, GRAY);
    }

    // city network (green)
    if (showMST) {
        int mstRoads[MAXR], mstCount;
        getMST(mstRoads, mstCount);                               // Module 2: Prim
        for (int i = 0; i < mstCount; i++) {
            int r = mstRoads[i];
            DrawLineEx(pos(roads[r].from), pos(roads[r].to), 5, DARKGREEN);
        }
    }

    // the route (blue)
    for (int i = 0; i < pathLength - 1; i++)
        DrawLineEx(pos(path[i]), pos(path[i + 1]), 6, BLUE);

    // pins and their names
    for (int i = 0; i < placeCount; i++) {
        Color color = DARKBLUE;
        if (part[i] != 1) color = GRAY;                           // cut off from the city
        if (i == startPlace) color = GREEN;
        if (i == endPlace) color = RED;

        if (i == foundPlace) DrawCircleV(pos(i), 12, ORANGE);     // search result
        DrawCircleV(pos(i), 7, color);
        drawText(places[i].name, places[i].x + 8, places[i].y - 19, 13, BLACK);
    }

    drawText(message, 12, 660, 18, DARKBLUE);
}

// ---------------- drawing the side panel (and handling its buttons) ----------------
void drawPanel() {
    hint = "Move the mouse over a button to see what it does.";
    drawText("NavISB", 812, 6, 24, DARKBLUE);

    // ----- 1. find a place -----
    drawText("FIND A PLACE  -  type a name here", 812, 36, 12, DARKGRAY);
    DrawRectangleLines(812, 52, 329, 28, DARKGRAY);
    drawText(typed + "|", 820, 59, 14, BLACK);
    if (button(1150, 52, 160, "Search on Map", "Finds the typed place and marks its pin in orange (Hash Table).")
        || IsKeyPressed(KEY_ENTER)) {
        foundPlace = searchPlace(typed);                          // Module 1: Hash Table
        if (foundPlace == -1) message = "\"" + typed + "\" was not found.";
        else message = "Found " + places[foundPlace].name + " (" + places[foundPlace].category + "), marked in orange.";
    }

    // ----- 2. place directory (uses the typed name) -----
    drawText("PLACE DIRECTORY  -  uses the name typed above", 812, 88, 12, DARKGRAY);
    if (button(812, 104, 160, "Add Name", "Adds the typed name to the place directory (AVL Tree insert).") && typed != "") {
        dirInsert(typed);                                         // Module 3: AVL insert
        showDirectory(0);
        message = typed + " was added to the directory.";
    }
    if (button(981, 104, 160, "Remove Name", "Removes the typed name from the place directory (AVL Tree delete).") && typed != "") {
        if (dirSearch(typed)) message = typed + " was removed from the directory.";
        else                  message = typed + " is not in the directory.";
        dirRemove(typed);                                         // Module 3: AVL delete
        showDirectory(0);
    }
    if (button(1150, 104, 160, "Is It Listed?", "Checks if the typed name is in the directory (AVL Tree search).") && typed != "") {
        if (dirSearch(typed)) message = typed + " is in the directory.";      // Module 3: AVL search
        else                  message = typed + " is not in the directory (check capital letters).";
    }
    if (button(812, 136, 160, "Show A-Z", "Lists the directory in alphabetical order (Inorder traversal).")) showDirectory(0);
    if (button(981, 136, 160, "Show Preorder", "Lists the directory in Preorder: node, left, right.")) showDirectory(1);
    if (button(1150, 136, 160, "Show Postorder", "Lists the directory in Postorder: left, right, node.")) showDirectory(2);

    // ----- 3. lists of places -----
    drawText("LISTS OF PLACES", 812, 172, 12, DARKGRAY);
    if (button(812, 188, 160, "Sort A-Z", "Lists all places sorted by name, using the sorting method below.")) showSorted(0);
    if (button(981, 188, 160, "Sort by Category", "Lists all places grouped by category (Sector, Landmark, Park ...).")) showSorted(1);
    if (button(1150, 188, 160, "Nearest to Start", "Lists places from nearest to farthest from the green start pin.")) {
        if (startPlace == -1) message = "Click a pin first, then press Nearest to Start.";
        else showSorted(2);
    }
    if (button(812, 220, 244, "Sorting method: " + algoNames[algo], "Click to change: Bubble, Selection, Insertion, Merge, Quick.")) {
        algo++;                                                   // next algorithm
        if (algo == 5) algo = 0;
    }
    if (button(1066, 220, 244, "Top 5 Searched", "Shows the five places you searched for most often (Max-Heap).")) showTop5();

    // ----- 4. roads -----
    drawText("ROADS  -  click a road on the map to block or open it", 812, 256, 12, DARKGRAY);
    if (button(812, 272, 160, "Show City Network", "Shows in green the shortest set of roads joining every place (MST).")) {
        showMST = !showMST;
        int mstRoads[MAXR], mstCount;
        float km = getMST(mstRoads, mstCount);                    // Module 2: Prim
        if (showMST) message = TextFormat("City network: %d roads, %.1f km in total (green).", mstCount, km);
        else         message = "City network hidden.";
    }
    if (button(981, 272, 160, "Show Cut-off Areas", "Lists the places that blocked roads have cut off from the city (DFS).")) showParts();
    if (button(1150, 272, 160, "Reset Everything", "Clears the pins, the route and the list, and opens all roads.")) resetAll();

    // ----- the result list (two columns of 20 lines) -----
    drawText(listTitle, 812, 310, 15, DARKBLUE);
    for (int i = 0; i < lineCount && i < 40; i++) {
        int column = i / 20;
        int row = i % 20;
        drawText(lines[i], 812 + column * 250, 332 + row * 16, 14, BLACK);
    }

    // ----- what the button under the mouse does -----
    drawText(hint, 812, 667, 14, DARKGRAY);
}

// ---------------- the program starts here ----------------
int main() {
    // load the data and build every data structure
    loadPlaces();
    loadRoads();
    buildGraph();                                                 // Module 2: Graph
    for (int i = 0; i < placeCount; i++) {
        hashInsert(i);                                            // Module 1: Hash Table
        dirInsert(places[i].name);                                // Module 3: AVL Tree
    }
    countParts(part);

    // open the window (it can be resized and maximized)
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(SCREEN_W, SCREEN_H, "NavISB - Offline Islamabad Navigator");
    SetTargetFPS(60);
    Texture2D map = LoadTexture("Assets/map.png");
    font = LoadFontEx("Assets/font.ttf", 28, 0, 0);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);

    while (!WindowShouldClose()) {
        // Zoom: everything is drawn for the designed screen size and then
        // enlarged to fit the real size of the window.
        Camera2D camera = {0};
        camera.zoom = (float)GetScreenWidth() / SCREEN_W;
        if ((float)GetScreenHeight() / SCREEN_H < camera.zoom) camera.zoom = (float)GetScreenHeight() / SCREEN_H;
        mouse = GetScreenToWorld2D(GetMousePosition(), camera);

        // keyboard: typing in the search box
        int key = GetCharPressed();
        if (key >= 32 && key <= 126 && typed.length() < 24) typed = typed + (char)key;
        if (IsKeyPressed(KEY_BACKSPACE) && typed != "") typed.erase(typed.length() - 1);

        // mouse: click on the map
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && mouse.x < 800 && mouse.y < 650) clickOnMap();

        // draw everything
        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode2D(camera);
        drawMap(map);
        drawPanel();
        EndMode2D();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
