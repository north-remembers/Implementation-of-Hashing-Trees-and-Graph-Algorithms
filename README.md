# DSA Assignment 4 – Information and Navigation System

## Student Information
- **Name:** Awais
- **University:** University of Haripur
- **Department:** Information Technology
- **Roll Number:** F24-0922
- **Course:** Data Structures and Algorithms
- **Assignment:** 4
- **Programming Language:** C++

## Project Overview
This project implements hashing, binary search trees, graph algorithms, Dijkstra's shortest-path algorithm, and topological sorting using C++.

## Implemented Concepts

### 1. Hashing
- Separate Chaining
- Linear Probing
- Insertion, searching and deletion
- Collision handling and load factor

### 2. Binary Search Tree
- Insertion and searching
- Inorder, preorder and postorder traversal
- Minimum and maximum values
- Height calculation and node deletion

### 3. Graph Algorithms
- Seven-location weighted, undirected graph
- Adjacency representation
- Breadth-First Search (BFS)
- Depth-First Search (DFS)

### 4. Dijkstra's Algorithm
- Array-based binary min-heap
- Shortest-distance calculation
- Shortest-path reconstruction

### 5. Topological Sorting
- Kahn's algorithm
- Course dependency ordering
- Cycle detection

## Personalized Parameters
| Parameter | Value |
|---|---:|
| RR | 22 |
| T | 2 |
| U | 2 |
| Hash Table Size | 13 |
| Graph Start Vertex | 1 |
| Graph Destination Vertex | 4 |

**Hash Function:**  
`h(key) = (ASCII Sum(key) + 22) mod 13`

**BST Key Formula:**  
`keyᵢ = (22 + 13 × i) mod 100`

## Project Structure
```text
DSA-Assignment-4-F24-0922/
│
├── README.md
│
├── Source_Code/
│   └── Assignment4.cpp
│
├── Screenshots/
│   ├── Hashing/
│   ├── BST/
│   ├── Graph/
│   ├── Dijkstra/
│   └── Topological_Sort/
│
└── Report/
    └── Assignment4_Report.pdf
```

## How to Compile and Run

Compile using a C++ compiler:

```bash
g++ -std=c++11 Source_Code/Assignment4.cpp -o Assignment4
```

Run on Windows
