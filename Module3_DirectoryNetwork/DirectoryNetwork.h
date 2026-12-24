// DirectoryNetwork.h - MODULE 3: Place Directory & Road Closures
#ifndef DIRECTORYNETWORK_H
#define DIRECTORYNETWORK_H
#include "Data.h"

// Place directory (AVL Tree sorted by name)
void dirInsert(string name);
void dirRemove(string name);
bool dirSearch(string name);
int  listDirectory(string out[], int order);  // 0 = Inorder (A-Z), 1 = Preorder, 2 = Postorder

// Road closures
void blockRoad(int road);                     // blocks the road, or opens it again
bool isReachable(int start, int end);         // BFS
int  countParts(int part[]);                  // DFS: part[p] = which part place p is in
#endif
