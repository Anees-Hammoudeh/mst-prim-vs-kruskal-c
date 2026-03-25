# Minimum Spanning Tree (Prim vs Kruskal) in C

This project implements and compares two classical graph algorithms — **Prim’s Algorithm** and **Kruskal’s Algorithm** — to construct a Minimum Spanning Tree (MST) for a network of cities.

## 📌 Overview

Given a set of cities and distances between them, the goal is to connect all cities with the minimum possible total cost. This is achieved using MST algorithms.

The program:
- Reads graph data from a file (`cities.txt`)
- Builds a graph using adjacency lists and edge lists
- Applies both Prim and Kruskal algorithms
- Calculates total MST cost
- Measures execution time
- Compares both algorithms

---

## ⚙️ Features

- Graph representation using:
  - Adjacency List (for Prim)
  - Edge List (for Kruskal)
- Custom Min-Heap implementation (Prim)
- Merge Sort for edge sorting (Kruskal)
- Union-Find (Disjoint Set) for cycle detection
- Execution time measurement using `clock()`
- Interactive menu system

---

## 🧠 Algorithms Implemented

### 🔹 Prim’s Algorithm
- Uses a Min-Heap
- Starts from a source city
- Expands MST step by step

### 🔹 Kruskal’s Algorithm
- Sorts edges by weight
- Uses Union-Find to avoid cycles
- Builds MST by selecting smallest edges

---

## 📂 Input Format

The program reads from a file named `cities.txt`:

City1#City2#Distance
Jerusalem#Gaza#41
Akka#Haifa#35
Jenin#Nablus#24

---

## 🖥️ Menu Options

1. Load cities
2. Apply Prim Algorithm
3. Apply Kruskal Algorithm
4. Compare both algorithms
5. Exit

---

## 📊 Output

- MST edges
- Total cost of MST
- Execution time for each algorithm
- Comparison between Prim and Kruskal

---


## 📚 Learning Outcomes

- Graph representation
- Minimum Spanning Tree algorithms
- Heap (Priority Queue)
- Union-Find data structure
- Algorithm comparison and analysis
- Performance measurement

---

## 👨‍💻 Author

Anis DarHammouda

---

## 📌 Notes

This is an academic project for a Data Structures course.
