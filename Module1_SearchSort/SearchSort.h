// SearchSort.h - MODULE 1: Location Search & Sorting
#ifndef SEARCHSORT_H
#define SEARCHSORT_H
#include "Data.h"

extern int comparisons;                       // comparisons made by the last sort

void  hashInsert(int place);                  // add one place to the hash table
int   searchPlace(string name);               // returns the place number, or -1
float straightKm(int a, int b);               // straight-line distance on the map
void  sortPlaces(int order[], int key, int algo, int from);
        // key : 0 = name, 1 = category, 2 = distance from place 'from'
        // algo: 0 = Bubble, 1 = Selection, 2 = Insertion, 3 = Merge, 4 = Quick
int   topSearched(int top[]);                 // fills top[] with the 5 most searched
#endif
