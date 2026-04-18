# SkyNet Air Traffic Control Simulator

A terminal-based Air Traffic Control system built in C++ as a Data Structures project.

## Features
- Real-time airspace radar visualization
- Flight priority queue using a Min-Heap
- Dijkstra's algorithm for safe route finding
- AVL Tree for flight history and logs
- Hash Table for O(1) flight lookup
- Emergency declaration and auto-priority upgrade
- Save/load system state

## Data Structures Used
- Graph (adjacency list) — airspace network
- MinHeap — landing priority queue
- AVL Tree — flight log with timestamps
- HashTable — fast flight lookup by ID

## How to Run
```bash
g++ -o skynet main.cpp AVL.cpp Flight.cpp Graph.cpp HashTable.cpp IO.cpp MinHeap.cpp Radar.cpp Utils.cpp
./skynet
```

## Project Structure
| File | Purpose |
|---|---|
| `main.cpp` | Entry point and menu system |
| `Graph.cpp/h` | Airspace graph + Dijkstra |
| `MinHeap.cpp/h` | Landing priority queue |
| `AVL.cpp/h` | Flight history log |
| `HashTable.cpp/h` | Flight lookup |
| `Radar.cpp/h` | Grid visualization |

## Course
Data Structures — FAST-NUCES (2025)
