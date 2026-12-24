// Data.cpp - SHARED CORE: loads the two text files into arrays
#include "Data.h"
#include <fstream>

Place places[MAXP];
Road  roads[MAXR];
int   placeCount = 0, roadCount = 0;

// Each line of Data/locations.txt:  id  x  y  category  name
void loadPlaces() {
    ifstream file("Data/locations.txt");
    int id;
    while (file >> id) {
        file >> places[id].x >> places[id].y >> places[id].category >> ws;
        getline(file, places[id].name);
        places[id].searches = 0;
        placeCount++;
    }
}

// Each line of Data/roads.txt:  from  to  km  road name
void loadRoads() {
    ifstream file("Data/roads.txt");
    int from;
    while (file >> from) {
        roads[roadCount].from = from;
        file >> roads[roadCount].to >> roads[roadCount].km >> ws;
        getline(file, roads[roadCount].name);
        roads[roadCount].blocked = false;
        roadCount++;
    }
}
