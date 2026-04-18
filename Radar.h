#ifndef RADAR_H
#define RADAR_H

#include "Graph.h"
#include "HashTable.h"
#include "Config.h"

class Radar {
private:
    int gridRows;
    int gridCols;
    char** grid;
    Graph* graph;

    void allocateGrid();
    void deallocateGrid();

public:
    Radar();
    Radar(int rows, int cols);
    ~Radar();

    void resizeGrid(int rows, int cols);
    void setGraph(Graph* g);

    void clearGrid();
    void placeAirports(Graph& g);
    void placePlanes(HashTable& hashTable);

    void draw(HashTable& hashTable); // Updated version
};

#endif
