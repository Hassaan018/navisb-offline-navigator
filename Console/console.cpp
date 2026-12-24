// console.cpp - text-menu version of NavISB (used to test every module without graphics)
#include <iostream>
#include "SearchSort.h"
#include "RouteFinder.h"
#include "DirectoryNetwork.h"

int askPlace(string question) {               // keeps asking until the name is found
    string name;
    while (true) {
        cout << question;
        getline(cin, name);
        int p = searchPlace(name);
        if (p != -1) return p;
        cout << "  Place not found, try again.\n";
    }
}

int main() {
    loadPlaces(); loadRoads(); buildGraph();
    cout << fixed; cout.precision(1);                 // show km with 1 decimal place
    for (int i = 0; i < placeCount; i++) { hashInsert(i); dirInsert(places[i].name); }
    const char* algoNames[5] = {"Bubble", "Selection", "Insertion", "Merge", "Quick"};
    string keyNames[3] = {"name", "category", "distance"}, orderNames[3] = {"Inorder (A-Z)", "Preorder", "Postorder"};
    int order[MAXP], path[MAXP], pathRoads[MAXP], mst[MAXR], part[MAXP], n, choice;
    string names[MAXP], name;

    while (true) {
        cout << "\n===== NavISB (console) =====\n"
             << "1. Search a place        6. Add to directory\n"
             << "2. Sort places           7. Remove from directory\n"
             << "3. Top-5 most searched   8. Block / unblock a road\n"
             << "4. Shortest route        9. City network (MST)\n"
             << "5. Show directory        0. Exit\nChoice: ";
        cin >> choice; cin.ignore();
        if (choice == 0) break;
        if (choice == 1) {
            int p = askPlace("Place name: ");
            cout << places[p].name << " | " << places[p].category << " | pin at (" << places[p].x << ", " << places[p].y << ")\n";
        }
        if (choice == 2) {
            int key, from = 0;
            cout << "Sort by 0 = name, 1 = category, 2 = distance: "; cin >> key; cin.ignore();
            if (key == 2) from = askPlace("Distance from which place: ");
            for (int algo = 0; algo < 5; algo++) {            // all five sorts on the same list
                sortPlaces(order, key, algo, from);
                cout << algoNames[algo] << " Sort: " << comparisons << " comparisons\n";
            }
            cout << "--- Places sorted by " << keyNames[key] << " ---\n";
            for (int i = 0; i < placeCount; i++) {
                cout << places[order[i]].name << " (" << places[order[i]].category;
                if (key == 2) cout << ", " << straightKm(from, order[i]) << " km";
                cout << ")\n";
            }
        }
        if (choice == 3) {
            n = topSearched(order);
            for (int i = 0; i < n; i++) cout << i + 1 << ". " << places[order[i]].name << " - " << places[order[i]].searches << " searches\n";
        }
        if (choice == 4) {
            int a = askPlace("From: "), b = askPlace("To: ");
            if (!isReachable(a, b)) { cout << "No route: the destination is cut off by blocked roads.\n"; continue; }
            float km = getRoute(a, b, path, pathRoads, n);
            for (int i = 0; i < n - 1; i++) cout << places[path[i]].name << "  --" << roads[pathRoads[i]].name << "-->  ";
            cout << places[b].name << "\nDistance: " << km << " km, time: about " << int(km / 40 * 60 + 0.5) << " minutes\n";
        }
        if (choice == 5)
            for (int t = 0; t < 3; t++) {
                n = listDirectory(names, t);
                cout << "--- " << orderNames[t] << " ---\n";
                for (int i = 0; i < n; i++) cout << names[i] << (i < n - 1 ? ", " : "\n");
            }
        if (choice == 6 || choice == 7) {
            cout << "Name: "; getline(cin, name);
            if (choice == 6) dirInsert(name); else dirRemove(name);
            cout << "Done. In directory now: " << (dirSearch(name) ? "yes" : "no") << "\n";
        }
        if (choice == 8) {
            for (int r = 0; r < roadCount; r++)
                cout << r << ". " << places[roads[r].from].name << " - " << places[roads[r].to].name << " (" << roads[r].name << ")" << (roads[r].blocked ? "  [BLOCKED]\n" : "\n");
            int r; cout << "Road number: "; cin >> r; cin.ignore();
            blockRoad(r);
            n = countParts(part);
            cout << "The city is now in " << n << " part(s).\n";
            for (int k = 2; k <= n; k++) {
                cout << "Cut off (part " << k << "): ";
                for (int i = 0; i < placeCount; i++) if (part[i] == k) cout << places[i].name << "  ";
                cout << "\n";
            }
        }
        if (choice == 9) {
            float km = getMST(mst, n);
            for (int i = 0; i < n; i++) cout << places[roads[mst[i]].from].name << " - " << places[roads[mst[i]].to].name << " (" << roads[mst[i]].km << " km)\n";
            cout << n << " roads, " << km << " km in total\n";
        }
    }
    return 0;
}
