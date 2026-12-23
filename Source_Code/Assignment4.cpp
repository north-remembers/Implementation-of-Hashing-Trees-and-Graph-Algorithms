#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

const int RR = 22;
const int M = 13;
const int V = 7;

string locations[V] = {
    "Faisal Mosque",
    "Jinnah Super Market",
    "Pakistan Monument",
    "Lake View Park",
    "Liaquat Bagh",
    "Raja Bazaar",
    "Ayub National Park"
};

// ================= BANNER =================

void banner() {
    time_t now = time(0);
    tm *t = localtime(&now);

    cout << "\n============================================\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "              ASSIGNMENT 4\n";
    cout << "Student Name : Muhammad Awais Azhar\n";
    cout << "Roll Number  : F24-0922\n";
    cout << "Date         : " << put_time(t, "%d-%m-%Y") << "\n";
    cout << "Time         : " << put_time(t, "%H:%M:%S") << "\n";
    cout << "============================================\n";
}

int hashFunction(string key) {
    int sum = 0;
    for (int i = 0; i < (int)key.length(); i++)
        sum += (int)key[i];

    return (sum + RR) % M;
}

// ================= HASHING: CHAINING =================

struct HashNode {
    string key;
    HashNode *next;

    HashNode(string k) {
        key = k;
        next = NULL;
    }
};

class ChainingHash {
    HashNode *table[M];

public:
    ChainingHash() {
        for (int i = 0; i < M; i++)
            table[i] = NULL;
    }

    void insert(string key) {
        int index = hashFunction(key);
        HashNode *n = new HashNode(key);

        if (table[index] == NULL)
            table[index] = n;
        else {
            HashNode *p = table[index];
            while (p->next != NULL)
                p = p->next;
            p->next = n;
        }

        cout << key << " inserted at index " << index << endl;
    }

    bool search(string key) {
        int index = hashFunction(key);
        HashNode *p = table[index];

        while (p != NULL) {
            if (p->key == key)
                return true;
            p = p->next;
        }
        return false;
    }

    void remove(string key) {
        int index = hashFunction(key);
        HashNode *p = table[index];
        HashNode *prev = NULL;

        while (p != NULL) {
            if (p->key == key) {
                if (prev == NULL)
                    table[index] = p->next;
                else
                    prev->next = p->next;

                delete p;
                cout << "Deleted: " << key << endl;
                return;
            }

            prev = p;
            p = p->next;
        }

        cout << "Key not found.\n";
    }

    void display() {
        cout << "\n--- CHAINING HASH TABLE ---\n";
        for (int i = 0; i < M; i++) {
            cout << i << " : ";
            HashNode *p = table[i];

            while (p != NULL) {
                cout << p->key << " -> ";
                p = p->next;
            }
            cout << "NULL\n";
        }
    }
};

// ================= LINEAR PROBING =================

class LinearHash {
    string table[M];
    bool occupied[M];

public:
    LinearHash() {
        for (int i = 0; i < M; i++) {
            table[i] = "";
            occupied[i] = false;
        }
    }

    void insert(string key) {
        int index = hashFunction(key);
        int start = index;

        while (occupied[index]) {
            cout << "Collision at index " << index << endl;
            index = (index + 1) % M;

            if (index == start) {
                cout << "Table full!\n";
                return;
            }
        }

        table[index] = key;
        occupied[index] = true;
        cout << key << " inserted at index " << index << endl;
    }

    void display() {
        cout << "\n--- LINEAR PROBING HASH TABLE ---\n";
        for (int i = 0; i < M; i++) {
            cout << i << " : ";
            if (occupied[i])
                cout << table[i];
            else
                cout << "EMPTY";
            cout << endl;
        }
    }
};

// ================= BINARY SEARCH TREE =================

struct TreeNode {
    int data;
    TreeNode *left, *right;

    TreeNode(int x) {
        data = x;
        left = right = NULL;
    }
};

class BST {
    TreeNode *root;

    TreeNode* insertNode(TreeNode *p, int x) {
        if (p == NULL)
            return new TreeNode(x);

        if (x < p->data)
            p->left = insertNode(p->left, x);
        else if (x > p->data)
            p->right = insertNode(p->right, x);

        return p;
    }

    void inorder(TreeNode *p) {
        if (p) {
            inorder(p->left);
            cout << p->data << " ";
            inorder(p->right);
        }
    }

    void preorder(TreeNode *p) {
        if (p) {
            cout << p->data << " ";
            preorder(p->left);
            preorder(p->right);
        }
    }

    void postorder(TreeNode *p) {
        if (p) {
            postorder(p->left);
            postorder(p->right);
            cout << p->data << " ";
        }
    }

    int height(TreeNode *p) {
        if (p == NULL)
            return -1;

        int l = height(p->left);
        int r = height(p->right);

        return 1 + (l > r ? l : r);
    }

    TreeNode* minimum(TreeNode *p) {
        while (p && p->left)
            p = p->left;
        return p;
    }

    TreeNode* deleteNode(TreeNode *p, int x) {
        if (p == NULL)
            return NULL;

        if (x < p->data)
            p->left = deleteNode(p->left, x);
        else if (x > p->data)
            p->right = deleteNode(p->right, x);
        else {
            if (p->left == NULL) {
                TreeNode *temp = p->right;
                delete p;
                return temp;
            }
            else if (p->right == NULL) {
                TreeNode *temp = p->left;
                delete p;
                return temp;
            }

            TreeNode *temp = minimum(p->right);
            p->data = temp->data;
            p->right = deleteNode(p->right, temp->data);
        }

        return p;
    }

    bool searchNode(TreeNode *p, int x) {
        if (p == NULL)
            return false;

        if (p->data == x)
            return true;

        if (x < p->data)
            return searchNode(p->left, x);

        return searchNode(p->right, x);
    }

    void showTree(TreeNode *p, int space) {
        if (p == NULL)
            return;

        space += 5;
        showTree(p->right, space);

        cout << endl;
        for (int i = 5; i < space; i++)
            cout << " ";

        cout << p->data << endl;

        showTree(p->left, space);
    }

public:
    BST() {
        root = NULL;
    }

    void insert(int x) {
        root = insertNode(root, x);
    }

    void showTraversals() {
        cout << "Inorder: ";
        inorder(root);

        cout << "\nPreorder: ";
        preorder(root);

        cout << "\nPostorder: ";
        postorder(root);
        cout << endl;
    }

    void showHeight() {
        cout << "Tree height: " << height(root) << endl;
    }

    void showMinMax() {
        TreeNode *p = root;

        while (p->left)
            p = p->left;
        cout << "Smallest: " << p->data << endl;

        p = root;
        while (p->right)
            p = p->right;
        cout << "Largest: " << p->data << endl;
    }

    void search(int x) {
        cout << x << (searchNode(root, x) ?
            " found in BST.\n" : " not found in BST.\n");
    }

    void deleteKey(int x) {
        root = deleteNode(root, x);
        cout << "Deleted root key: " << x << endl;
    }

    void display() {
        showTree(root, 0);
    }
};

// ================= GRAPH =================

int graph[V][V] = {
    {0, 5, 7, 8, 0, 0, 0},
    {5, 0, 4, 0, 12, 0, 0},
    {7, 4, 0, 6, 0, 0, 0},
    {8, 0, 6, 0, 0, 10, 0},
    {0, 12, 0, 0, 0, 3, 5},
    {0, 0, 0, 10, 3, 0, 4},
    {0, 0, 0, 0, 5, 4, 0}
};

void displayGraph() {
    cout << "\n--- LOCATIONS ---\n";
    for (int i = 0; i < V; i++)
        cout << i << " : " << locations[i] << endl;

    cout << "\n--- ADJACENCY LIST ---\n";

    for (int i = 0; i < V; i++) {
        cout << locations[i] << " : ";

        for (int j = 0; j < V; j++)
            if (graph[i][j] > 0)
                cout << locations[j] << "("
                     << graph[i][j] << " km), ";

        cout << endl;
    }
}

void sortNeighbours(int neighbours[], int count) {
    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - i - 1; j++)
            if (locations[neighbours[j]] >
                locations[neighbours[j + 1]]) {
                int temp = neighbours[j];
                neighbours[j] = neighbours[j + 1];
                neighbours[j + 1] = temp;
            }
}

void BFS(int start) {
    bool visited[V] = {};
    int queue[V], front = 0, rear = 0;

    visited[start] = true;
    queue[rear++] = start;

    cout << "\nBFS: ";

    while (front < rear) {
        int u = queue[front++];
        cout << locations[u] << " -> ";

        int neighbours[V], count = 0;

        for (int i = 0; i < V; i++)
            if (graph[u][i] > 0 && !visited[i])
                neighbours[count++] = i;

        sortNeighbours(neighbours, count);

        for (int i = 0; i < count; i++) {
            int v = neighbours[i];
            if (!visited[v]) {
                visited[v] = true;
                queue[rear++] = v;
            }
        }
    }
    cout << "END\n";
}

void DFSvisit(int u, bool visited[]) {
    visited[u] = true;
    cout << locations[u] << " -> ";

    int neighbours[V], count = 0;

    for (int i = 0; i < V; i++)
        if (graph[u][i] > 0 && !visited[i])
            neighbours[count++] = i;

    sortNeighbours(neighbours, count);

    for (int i = 0; i < count; i++)
        if (!visited[neighbours[i]])
            DFSvisit(neighbours[i], visited);
}

void DFS(int start) {
    bool visited[V] = {};
    cout << "\nDFS: ";
    DFSvisit(start, visited);
    cout << "END\n";
}

// ================= BINARY MIN HEAP =================

struct HeapItem {
    int distance;
    int vertex;
};

class MinHeap {
    HeapItem heap[500];
    int size;

    bool smaller(HeapItem a, HeapItem b) {
        if (a.distance != b.distance)
            return a.distance < b.distance;
        return a.vertex < b.vertex;
    }

    void swapItems(int a, int b) {
        HeapItem temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }

    void heapifyDown(int i) {
        while (true) {
            int smallest = i;
            int l = 2 * i + 1;
            int r = 2 * i + 2;

            if (l < size && smaller(heap[l], heap[smallest]))
                smallest = l;

            if (r < size && smaller(heap[r], heap[smallest]))
                smallest = r;

            if (smallest == i)
                break;

            swapItems(i, smallest);
            i = smallest;
        }
    }

public:
    MinHeap() {
        size = 0;
    }

    void display() {
        cout << "Heap: ";
        for (int i = 0; i < size; i++)
            cout << "(" << heap[i].vertex << ","
                 << heap[i].distance << ") ";
        cout << endl;
    }

    void insert(int vertex, int distance, bool trace = false) {
        if (size >= 500)
            return;

        heap[size].vertex = vertex;
        heap[size].distance = distance;

        int i = size++;

        while (i > 0) {
            int parent = (i - 1) / 2;

            if (!smaller(heap[i], heap[parent]))
                break;

            swapItems(i, parent);
            i = parent;
        }

        if (trace) {
            cout << "INSERT vertex " << vertex
                 << " distance " << distance << endl;
            display();
        }
    }

    HeapItem extractMin(bool trace = false) {
        HeapItem result = heap[0];

        heap[0] = heap[--size];

        if (size > 0)
            heapifyDown(0);

        if (trace) {
            cout << "EXTRACT MIN vertex " << result.vertex
                 << " distance " << result.distance << endl;
            display();
        }

        return result;
    }

    bool empty() {
        return size == 0;
    }
};

// ================= DIJKSTRA =================

void dijkstra(int start, int destination) {
    const int INF = 1000000000;

    int dist[V], parent[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    MinHeap heap;
    int operations = 0;

    dist[start] = 0;
    heap.insert(start, 0, ++operations <= 5);

    while (!heap.empty()) {
        HeapItem current =
            heap.extractMin(++operations <= 5);

        int u = current.vertex;

        if (current.distance > dist[u])
            continue;

        for (int v = 0; v < V; v++) {
            if (graph[u][v] > 0 &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;

                heap.insert(v, dist[v], ++operations <= 5);
            }
        }
    }

    cout << "\n--- SHORTEST DISTANCES ---\n";

    for (int i = 0; i < V; i++) {
        cout << locations[i] << " : ";

        if (dist[i] == INF)
            cout << "Unreachable\n";
        else
            cout << dist[i] << " km\n";
    }

    cout << "\nShortest path from "
         << locations[start] << " to "
         << locations[destination] << ":\n";

    int path[V], count = 0;
    int p = destination;

    while (p != -1) {
        path[count++] = p;
        p = parent[p];
    }

    if (dist[destination] == INF) {
        cout << "No path available.\n";
        return;
    }

    for (int i = count - 1; i >= 0; i--) {
        cout << locations[path[i]];
        if (i > 0)
            cout << " -> ";
    }

    cout << "\nTotal distance: "
         << dist[destination] << " km\n";
}

// ================= TOPOLOGICAL SORT =================

const int C = 6;

string courses[C] = {
    "Programming Fundamentals",
    "Object Oriented Programming",
    "Data Structures",
    "Algorithms",
    "Database Systems",
    "Software Engineering"
};

int dependency[C][C] = {};

void addDependency(int a, int b) {
    dependency[a][b] = 1;
}

void topologicalSort() {
    int indegree[C] = {};

    for (int i = 0; i < C; i++)
        for (int j = 0; j < C; j++)
            if (dependency[i][j])
                indegree[j]++;

    int queue[C], front = 0, rear = 0;

    for (int i = 0; i < C; i++)
        if (indegree[i] == 0)
            queue[rear++] = i;

    int processed = 0;

    cout << "\nTopological Order: ";

    while (front < rear) {
        int u = queue[front++];
        cout << courses[u] << " -> ";
        processed++;

        for (int v = 0; v < C; v++) {
            if (dependency[u][v]) {
                indegree[v]--;

                if (indegree[v] == 0)
                    queue[rear++] = v;
            }
        }
    }

    if (processed < C)
        cout << "\nCycle detected! No valid topological order.\n";
    else
        cout << "END\n";
}

// ================= MAIN =================

int main() {
    banner();

    string keys[10] = {
        "Faisal Mosque",
        "Jinnah Super Market",
        "Pakistan Monument",
        "Lake View Park",
        "Liaquat Bagh",
        "Raja Bazaar",
        "Ayub National Park",
        "Home of JARVIS",
        "Rawalpindi Railway Station",
        "Centaurus Mall"
    };

    // PART 1: HASHING

    cout << "\n========== PART 1: HASHING ==========\n";

    ChainingHash chaining;

    for (int i = 0; i < 10; i++)
        chaining.insert(keys[i]);

    chaining.display();

    cout << "\nSearch existing: "
         << (chaining.search("Faisal Mosque") ? "Found" : "Not Found")
         << endl;

    cout << "Search missing: "
         << (chaining.search("Unknown Place") ? "Found" : "Not Found")
         << endl;

    chaining.remove("Faisal Mosque");
    chaining.display();

    cout << "Load factor after deletion: "
         << fixed << setprecision(2)
         << 9.0 / M << endl;

    LinearHash linear;

    cout << "\n--- LINEAR PROBING INSERTION ---\n";

    for (int i = 0; i < 10; i++)
        linear.insert(keys[i]);

    linear.display();

    // PART 2: BST

    cout << "\n========== PART 2: BST ==========\n";

    int bstKeys[10];

    cout << "Generated keys: ";

    for (int i = 0; i < 10; i++) {
        bstKeys[i] = (RR + 13 * i) % 100;
        cout << bstKeys[i] << " ";
    }

    cout << endl;

    BST tree;

    for (int i = 0; i < 10; i++)
        tree.insert(bstKeys[i]);

    cout << "\nBST structure:\n";
    tree.display();

    tree.showTraversals();
    tree.showHeight();
    tree.showMinMax();

    cout << "\nSearch key_5:\n";
    tree.search(bstKeys[5]);

    cout << "\nDelete root key_0:\n";
    tree.deleteKey(bstKeys[0]);

    tree.display();

    cout << "\nUpdated inorder: ";
    tree.showTraversals();

    // PART 3: GRAPH

    cout << "\n========== PART 3: GRAPH ==========\n";

    displayGraph();

    BFS(1);
    DFS(1);

    // PART 4: DIJKSTRA

    cout << "\n========== PART 4: DIJKSTRA ==========\n";

    dijkstra(1, 4);

    // PART 5: TOPOLOGICAL SORT

    cout << "\n========== PART 5: TOPOLOGICAL SORT ==========\n";

    addDependency(0, 1);
    addDependency(0, 2);
    addDependency(1, 3);
    addDependency(2, 3);
    addDependency(2, 4);
    addDependency(3, 5);
    addDependency(4, 5);

    cout << "\nOriginal dependency graph:\n";
    topologicalSort();

    cout << "\nAdding reverse edge to create cycle...\n";
    addDependency(3, 1);

    topologicalSort();

    cout << "\n========== PROGRAM COMPLETED ==========\n";

    return 0;
}
