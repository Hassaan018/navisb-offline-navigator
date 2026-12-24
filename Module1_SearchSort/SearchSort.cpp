// SearchSort.cpp - MODULE 1: Hash Table, five Sorting Algorithms, Max-Heap
#include "SearchSort.h"
#include <cmath>
#include <cctype>

// =====================================================================
// 1. HASH TABLE  (collisions are handled by chaining = a linked list)
// =====================================================================
const int TABLE_SIZE = 17;

struct HashNode {
    int place;                  // number of the place stored here
    HashNode* next;             // next node in the same chain
};
HashNode* table[TABLE_SIZE];    // table[h] = first node of chain h

// Makes a name lower-case, so "nust" and "NUST" are treated the same.
string lower(string s) {
    for (int i = 0; i < (int)s.length(); i++)
        s[i] = tolower(s[i]);
    return s;
}

// Hash function: add all the character codes, then take mod table size.
int hashOf(string name) {
    name = lower(name);
    int sum = 0;
    for (int i = 0; i < (int)name.length(); i++)
        sum = sum + name[i];
    return sum % TABLE_SIZE;
}

// Puts a place into the table (at the front of its chain).
void hashInsert(int place) {
    int h = hashOf(places[place].name);
    HashNode* node = new HashNode;
    node->place = place;
    node->next = table[h];
    table[h] = node;
}

// Finds a place by name. Only one chain is checked, so it is very fast.
int searchPlace(string name) {
    HashNode* node = table[hashOf(name)];
    while (node != NULL) {
        if (lower(places[node->place].name) == lower(name)) {
            places[node->place].searches++;      // counted for the Top-5 list
            return node->place;
        }
        node = node->next;
    }
    return -1;                                   // not found
}

// =====================================================================
// 2. SORTING
// We do not move the places themselves. We sort an array of place
// numbers (order[]), and before(a, b) decides which one comes first.
// =====================================================================
int comparisons = 0;            // how many comparisons the last sort made
int sortKey = 0;                // 0 = name, 1 = category, 2 = distance
int sortFrom = 0;               // distances are measured from this place

// Straight-line distance between two pins (36 pixels = about 1 km).
float straightKm(int a, int b) {
    float dx = places[a].x - places[b].x;
    float dy = places[a].y - places[b].y;
    return sqrt(dx * dx + dy * dy) / 36;
}

// Should place a come before place b?
bool before(int a, int b) {
    comparisons++;
    if (sortKey == 0) return places[a].name < places[b].name;
    if (sortKey == 1) return places[a].category < places[b].category;
    return straightKm(sortFrom, a) < straightKm(sortFrom, b);
}

void swapInts(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

// Bubble Sort: swap neighbours that are in the wrong order.
void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (before(a[j + 1], a[j]))
                swapInts(a[j], a[j + 1]);
}

// Selection Sort: find the smallest item and put it at position i.
void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int smallest = i;
        for (int j = i + 1; j < n; j++)
            if (before(a[j], a[smallest]))
                smallest = j;
        swapInts(a[i], a[smallest]);
    }
}

// Insertion Sort: take the next item and insert it into the sorted part.
void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && before(key, a[j])) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

// Merge Sort: sort the left half, sort the right half, then merge them.
void mergeSort(int a[], int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSort(a, left, mid);
    mergeSort(a, mid + 1, right);

    int temp[MAXP];
    int i = left, j = mid + 1, k = 0;
    while (i <= mid && j <= right) {
        if (before(a[j], a[i])) temp[k++] = a[j++];
        else                    temp[k++] = a[i++];
    }
    while (i <= mid)   temp[k++] = a[i++];
    while (j <= right) temp[k++] = a[j++];
    for (k = 0; k <= right - left; k++)
        a[left + k] = temp[k];
}

// Quick Sort: put smaller items left of the pivot, then sort both sides.
void quickSort(int a[], int low, int high) {
    if (low >= high) return;
    int pivot = a[high];                 // the last item is the pivot
    int i = low;
    for (int j = low; j < high; j++) {
        if (before(a[j], pivot)) {
            swapInts(a[i], a[j]);
            i++;
        }
    }
    swapInts(a[i], a[high]);             // pivot goes to its final position
    quickSort(a, low, i - 1);
    quickSort(a, i + 1, high);
}

void sortPlaces(int order[], int key, int algo, int from) {
    for (int i = 0; i < placeCount; i++)
        order[i] = i;
    sortKey = key;
    sortFrom = from;
    comparisons = 0;
    if (algo == 0) bubbleSort(order, placeCount);
    if (algo == 1) selectionSort(order, placeCount);
    if (algo == 2) insertionSort(order, placeCount);
    if (algo == 3) mergeSort(order, 0, placeCount - 1);
    if (algo == 4) quickSort(order, 0, placeCount - 1);
}

// =====================================================================
// 3. MAX-HEAP  (the most searched place is always at the top)
// Children of item i are at 2i+1 and 2i+2. Its parent is at (i-1)/2.
// =====================================================================
int maxHeap[MAXP];
int maxSize = 0;

// Is place a searched more often than place b?
bool more(int a, int b) {
    return places[a].searches > places[b].searches;
}

// Add at the end, then move it up while it is bigger than its parent.
void maxInsert(int place) {
    int i = maxSize;
    maxHeap[i] = place;
    maxSize++;
    while (i > 0 && more(maxHeap[i], maxHeap[(i - 1) / 2])) {
        swapInts(maxHeap[i], maxHeap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// Move item i down until both of its children are smaller.
void maxHeapify(int i) {
    int biggest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < maxSize && more(maxHeap[left], maxHeap[biggest])) biggest = left;
    if (right < maxSize && more(maxHeap[right], maxHeap[biggest])) biggest = right;
    if (biggest != i) {
        swapInts(maxHeap[i], maxHeap[biggest]);
        maxHeapify(biggest);
    }
}

// Take the top item out; the last item goes to the top and moves down.
int extractMax() {
    int top = maxHeap[0];
    maxSize--;
    maxHeap[0] = maxHeap[maxSize];
    maxHeapify(0);
    return top;
}

// Puts every searched place into the heap, then takes out the top five.
int topSearched(int top[]) {
    maxSize = 0;
    for (int i = 0; i < placeCount; i++)
        if (places[i].searches > 0)
            maxInsert(i);

    int count = 0;
    while (count < 5 && maxSize > 0) {
        top[count] = extractMax();
        count++;
    }
    return count;
}
