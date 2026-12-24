// RouteFinder.h - MODULE 2: Route Finding & City Network
#ifndef ROUTEFINDER_H
#define ROUTEFINDER_H
#include "Data.h"

const int MAXN = 12;                 // most roads that can meet at one place

struct Edge {
    int to;                          // the place this road leads to
    int road;                        // number of the road in roads[]
};

// Adjacency list: adj[p] is the list of roads that leave place p.
extern Edge adj[MAXP][MAXN];
extern int  adjCount[MAXP];          // how many roads place p has

void  buildGraph();                  // fills adj[] from roads[]

// Dijkstra. Returns the total km, or -1 if there is no route.
// path[]      = the places on the route, in order
// pathRoads[] = pathRoads[i] is the road from path[i] to path[i+1]
float getRoute(int start, int end, int path[], int pathRoads[], int &length);

// Prim. Fills mstRoads[] and returns the total km of the network.
float getMST(int mstRoads[], int &count);
#endif
