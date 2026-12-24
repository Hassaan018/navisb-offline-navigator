// Data.h - SHARED CORE: the places and roads used by every module
#ifndef DATA_H
#define DATA_H
#include <string>
using namespace std;

const int MAXP = 40;        // maximum number of places
const int MAXR = 80;        // maximum number of roads

struct Place { string name, category; int x, y, searches; };
struct Road  { int from, to; float km; string name; bool blocked; };

extern Place places[MAXP];
extern Road  roads[MAXR];
extern int   placeCount, roadCount;

void loadPlaces();          // reads Data/locations.txt
void loadRoads();           // reads Data/roads.txt
#endif
