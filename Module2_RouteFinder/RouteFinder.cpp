// RouteFinder.cpp - MODULE 2: Graph, Min-Heap, Dijkstra, Minimum Spanning Tree
#include "RouteFinder.h"

const float INF = 99999;             // "infinity" = not reached yet

// =====================================================================
// 1. GRAPH  (adjacency list)
// =====================================================================
Edge adj[MAXP][MAXN];
int  adjCount[MAXP];

void addEdge(int from, int to, int road) {
    adj[from][adjCount[from]].to = to;
    adj[from][adjCount[from]].road = road;
    adjCount[from]++;
}

// Every road is two-way, so it is added in both directions.
void buildGraph() {
    for (int r = 0; r < roadCount; r++) {
        addEdge(roads[r].from, roads[r].to, r);
        addEdge(roads[r].to, roads[r].from, r);
    }
}

// =====================================================================
// 2. MIN-HEAP  (our own priority queue: smallest key is always on top)
// Children of item i are at 2i+1 and 2i+2. Its parent is at (i-1)/2.
// =====================================================================
struct HeapItem {
    float key;                       // distance (Dijkstra) or road length (Prim)
    int place;
};
HeapItem minHeap[200];
int minSize = 0;

void swapItems(int a, int b) {
    HeapItem temp = minHeap[a];
    minHeap[a] = minHeap[b];
    minHeap[b] = temp;
}

// Add at the end, then move it up while it is smaller than its parent.
void minInsert(float key, int place) {
    int i = minSize;
    minHeap[i].key = key;
    minHeap[i].place = place;
    minSize++;
    while (i > 0 && minHeap[i].key < minHeap[(i - 1) / 2].key) {
        swapItems(i, (i - 1) / 2);
        i = (i - 1) / 2;
    }
}

// Move item i down until both of its children are bigger.
void heapify(int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < minSize && minHeap[left].key < minHeap[smallest].key) smallest = left;
    if (right < minSize && minHeap[right].key < minHeap[smallest].key) smallest = right;
    if (smallest != i) {
        swapItems(i, smallest);
        heapify(smallest);
    }
}

// Take the top item out; the last item goes to the top and moves down.
int extractMin() {
    int place = minHeap[0].place;
    minSize--;
    minHeap[0] = minHeap[minSize];
    heapify(0);
    return place;
}

// =====================================================================
// 3. DIJKSTRA  (shortest route from start to end)
// =====================================================================
float getRoute(int start, int end, int path[], int pathRoads[], int &length) {
    float dist[MAXP];                // shortest distance from start found so far
    int   prev[MAXP];                // the place we came from
    int   prevRoad[MAXP];            // the road we came on
    bool  done[MAXP];                // true when the place is finished

    for (int i = 0; i < placeCount; i++) {
        dist[i] = INF;
        prev[i] = -1;
        prevRoad[i] = -1;
        done[i] = false;
    }

    dist[start] = 0;
    minSize = 0;
    minInsert(0, start);

    while (minSize > 0) {
        int u = extractMin();        // nearest place that is not finished
        if (done[u]) continue;
        done[u] = true;

        for (int k = 0; k < adjCount[u]; k++) {       // look at every road of u
            int v = adj[u][k].to;
            int r = adj[u][k].road;
            if (roads[r].blocked) continue;           // closed road: ignore it

            float newDist = dist[u] + roads[r].km;
            if (newDist < dist[v]) {                  // found a shorter way to v
                dist[v] = newDist;
                prev[v] = u;
                prevRoad[v] = r;
                minInsert(newDist, v);
            }
        }
    }

    length = 0;
    if (dist[end] == INF) return -1;                  // no route exists

    // Walk back from end to start using prev[]. This gives the route backwards.
    int back[MAXP], backRoads[MAXP];
    int n = 0;
    int p = end;
    while (p != -1) {
        back[n] = p;
        backRoads[n] = prevRoad[p];
        n++;
        p = prev[p];
    }

    // Copy it into path[] the right way round.
    for (int i = 0; i < n; i++)
        path[i] = back[n - 1 - i];
    for (int i = 0; i < n - 1; i++)
        pathRoads[i] = backRoads[n - 2 - i];
    length = n;
    return dist[end];
}

// =====================================================================
// 4. MINIMUM SPANNING TREE  (Prim's Algorithm, using the same Min-Heap)
// Start from place 0 and always add the shortest road that reaches a new place.
// =====================================================================
float getMST(int mstRoads[], int &count) {
    float key[MAXP];                 // shortest road found to each place
    int   via[MAXP];                 // which road that is
    bool  inTree[MAXP];              // true when the place is connected
    float total = 0;

    for (int i = 0; i < placeCount; i++) {
        key[i] = INF;
        via[i] = -1;
        inTree[i] = false;
    }

    count = 0;
    key[0] = 0;
    minSize = 0;
    minInsert(0, 0);

    while (minSize > 0) {
        int u = extractMin();        // place with the shortest connecting road
        if (inTree[u]) continue;
        inTree[u] = true;

        if (via[u] != -1) {          // remember the road that connected it
            mstRoads[count] = via[u];
            count++;
            total = total + roads[via[u]].km;
        }

        for (int k = 0; k < adjCount[u]; k++) {
            int v = adj[u][k].to;
            int r = adj[u][k].road;
            if (roads[r].blocked || inTree[v]) continue;

            if (roads[r].km < key[v]) {
                key[v] = roads[r].km;
                via[v] = r;
                minInsert(roads[r].km, v);
            }
        }
    }
    return total;
}
