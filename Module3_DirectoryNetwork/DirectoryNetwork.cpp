// DirectoryNetwork.cpp - MODULE 3: AVL Tree, Traversals, BFS, DFS
#include "DirectoryNetwork.h"
#include "RouteFinder.h"             // for the adjacency list (adj)

// =====================================================================
// 1. AVL TREE  (a binary search tree that keeps itself balanced)
// Smaller names go left, bigger names go right.
// =====================================================================
struct Node {
    string name;
    int height;
    Node* left;
    Node* right;
};
Node* root = NULL;

int height(Node* n) {
    if (n == NULL) return 0;
    return n->height;
}

void updateHeight(Node* n) {
    int l = height(n->left);
    int r = height(n->right);
    if (l > r) n->height = l + 1;
    else       n->height = r + 1;
}

// Right rotation: the left child x moves up, y moves down to the right.
Node* rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

// Left rotation: the right child y moves up, x moves down to the left.
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

// If one side of n is 2 levels taller than the other, rotate to fix it.
Node* balance(Node* n) {
    updateHeight(n);
    int diff = height(n->left) - height(n->right);

    if (diff > 1) {                                       // left side too tall
        if (height(n->left->left) < height(n->left->right))
            n->left = rotateLeft(n->left);                // Left-Right case
        return rotateRight(n);                            // Left-Left case
    }
    if (diff < -1) {                                      // right side too tall
        if (height(n->right->right) < height(n->right->left))
            n->right = rotateRight(n->right);             // Right-Left case
        return rotateLeft(n);                             // Right-Right case
    }
    return n;                                             // already balanced
}

Node* insertNode(Node* n, string name) {
    if (n == NULL) {                                      // empty spot: put it here
        n = new Node;
        n->name = name;
        n->height = 1;
        n->left = NULL;
        n->right = NULL;
        return n;
    }
    if (name < n->name)      n->left = insertNode(n->left, name);
    else if (name > n->name) n->right = insertNode(n->right, name);
    return balance(n);
}

Node* removeNode(Node* n, string name) {
    if (n == NULL) return NULL;                           // name is not in the tree

    if (name < n->name) {
        n->left = removeNode(n->left, name);
    } else if (name > n->name) {
        n->right = removeNode(n->right, name);
    } else if (n->left == NULL) {                         // found: no left child
        Node* child = n->right;
        delete n;
        return child;
    } else if (n->right == NULL) {                        // found: no right child
        Node* child = n->left;
        delete n;
        return child;
    } else {                                              // found: two children
        Node* next = n->right;                            // next name in A-Z order =
        while (next->left != NULL)                        // smallest on the right side
            next = next->left;
        n->name = next->name;                             // copy it here...
        n->right = removeNode(n->right, next->name);      // ...and remove the copy
    }
    return balance(n);
}

void dirInsert(string name) { root = insertNode(root, name); }
void dirRemove(string name) { root = removeNode(root, name); }

bool dirSearch(string name) {
    Node* n = root;
    while (n != NULL) {
        if (name == n->name) return true;
        if (name < n->name) n = n->left;
        else                n = n->right;
    }
    return false;
}

// =====================================================================
// 2. TREE TRAVERSALS
// =====================================================================
void traverse(Node* n, int order, string out[], int &count) {
    if (n == NULL) return;
    if (order == 1) out[count++] = n->name;   // Preorder : node, left, right
    traverse(n->left, order, out, count);
    if (order == 0) out[count++] = n->name;   // Inorder  : left, node, right (A-Z)
    traverse(n->right, order, out, count);
    if (order == 2) out[count++] = n->name;   // Postorder: left, right, node
}

int listDirectory(string out[], int order) {
    int count = 0;
    traverse(root, order, out, count);
    return count;
}

// =====================================================================
// 3. ROAD CLOSURES
// =====================================================================
// Blocks the road. If it is already blocked, opens it again.
void blockRoad(int road) {
    roads[road].blocked = !roads[road].blocked;
}

// BFS: visit places level by level from 'start', using a queue.
bool isReachable(int start, int end) {
    int queue[MAXP];
    int front = 0, back = 0;
    bool visited[MAXP];
    for (int i = 0; i < placeCount; i++)
        visited[i] = false;

    queue[back++] = start;
    visited[start] = true;

    while (front < back) {
        int u = queue[front++];
        if (u == end) return true;
        for (int k = 0; k < adjCount[u]; k++) {
            int v = adj[u][k].to;
            int r = adj[u][k].road;
            if (!roads[r].blocked && !visited[v]) {
                visited[v] = true;
                queue[back++] = v;
            }
        }
    }
    return false;
}

// DFS: go as deep as possible. Every place we can reach gets the same part number.
void dfs(int u, int part[], int number) {
    part[u] = number;
    for (int k = 0; k < adjCount[u]; k++) {
        int v = adj[u][k].to;
        int r = adj[u][k].road;
        if (!roads[r].blocked && part[v] == 0)
            dfs(v, part, number);
    }
}

// Returns how many separate parts the city is in. part[p] = part number of place p.
int countParts(int part[]) {
    int parts = 0;
    for (int i = 0; i < placeCount; i++)
        part[i] = 0;                          // 0 = not visited yet
    for (int i = 0; i < placeCount; i++) {
        if (part[i] == 0) {
            parts++;
            dfs(i, part, parts);
        }
    }
    return parts;
}
