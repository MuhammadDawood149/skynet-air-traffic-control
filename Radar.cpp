#include "Radar.h"
#include <iostream>
#include <iomanip>

Radar::Radar() : gridRows(GRID_ROWS), gridCols(GRID_COLS), graph(nullptr) {
    allocateGrid();
    clearGrid();
}

Radar::Radar(int rows, int cols) : gridRows(rows), gridCols(cols), graph(nullptr) {
    allocateGrid();
    clearGrid();
}

Radar::~Radar() {
    deallocateGrid();
}

void Radar::allocateGrid() {
    grid = new char* [gridRows];
    for (int i = 0; i < gridRows; i++) {
        grid[i] = new char[gridCols];
    }
}

void Radar::deallocateGrid() {
    if (grid) {
        for (int i = 0; i < gridRows; i++) {
            delete[] grid[i];
        }
        delete[] grid;
        grid = nullptr;
    }
}

void Radar::resizeGrid(int rows, int cols) {
    deallocateGrid();
    gridRows = rows;
    gridCols = cols;
    allocateGrid();
    clearGrid();
}

void Radar::setGraph(Graph* g) {
    graph = g;
}

void Radar::clearGrid() {
    for (int i = 0; i < gridRows; i++) {
        for (int j = 0; j < gridCols; j++) {
            grid[i][j] = GRID_SYMBOL_EMPTY;
        }
    }
}

void Radar::placeAirports(Graph& g) {
    int nodeCount = g.getNodeCount();
    for (int i = 0; i < nodeCount; i++) {
        Node* node = g.getNode(i);
        if (node && node->isAirport) {
            int x = node->x;
            int y = node->y;
            if (x >= 0 && x < gridCols && y >= 0 && y < gridRows) {
                grid[y][x] = GRID_SYMBOL_AIRPORT;
            }
        }
    }
}

void Radar::placePlanes(HashTable& hashTable) {
    if (graph) {
        hashTable.placeOnRadar(grid, gridRows, gridCols, *graph);
    }
}

void Radar::draw(HashTable& hashTable) {
    if (!graph) {
        std::cout << "  [!] Radar not linked to graph!\n";
        return;
    }

    std::cout << "\n";

    std::cout << "      +";
    for (int i = 0; i < gridCols * 2; i++) {
        std::cout << "-";
    }
    std::cout << "+\n";

    std::cout << "       ";
    for (int i = 0; i < gridCols; i++) {
        std::cout << std::setw(2) << i;
    }
    std::cout << "\n";

    int nodeCount = graph->getNodeCount();

    int flightArraySize = 100;
    Flight** flights = new Flight * [flightArraySize];
    int flightCount = 0;
    hashTable.getAllFlights(flights, flightCount, flightArraySize);

    if (flightCount >= flightArraySize) {
        delete[] flights;
        flights = new Flight * [flightCount + 10];
        flightCount = 0;
        hashTable.getAllFlights(flights, flightCount);
    }

    for (int i = 0; i < gridRows; i++) {
        std::string airportName = "";
        for (int n = 0; n < nodeCount; n++) {
            Node* node = graph->getNode(n);
            if (node && node->isAirport && node->y == i) {
                airportName = node->id;
                break;
            }
        }

        std::string planeInfo = "";
        for (int f = 0; f < flightCount; f++) {
            Flight* flight = flights[f];
            if (flight && flight->inAir && !flight->crashed) {
                Node* node = graph->getNode(flight->nodeIndex);
                if (node && node->y == i) {
                    if (!planeInfo.empty()) {
                        planeInfo += ", ";
                    }
                    planeInfo += flight->id + "(" + std::to_string(flight->fuel_percent) + "%)";
                }
            }
        }

        std::cout << "  " << std::setw(2) << i << " ";

        std::cout << "|";

        for (int j = 0; j < gridCols; j++) {
            std::cout << grid[i][j] << " ";
        }

        std::cout << "|";

        if (!airportName.empty()) {
            std::cout << "  <" << airportName << ">";
        }

        if (!planeInfo.empty()) {
            if (!airportName.empty()) {
                std::cout << " | ";
            }
            else {
                std::cout << "  ";
            }
            std::cout << "[" << planeInfo << "]";
        }

        std::cout << "\n";
    }

    std::cout << "      +";
    for (int i = 0; i < gridCols * 2; i++) {
        std::cout << "-";
    }
    std::cout << "+\n";

    std::cout << "\n  LEGEND: [A] = Airport  |  [P] = Flight  |  [.] = Empty Sky\n";

    std::cout << "\n  ACTIVE FLIGHTS:\n";
    std::cout << "  ------------------------------------------------------------\n";

    if (flightCount == 0) {
        std::cout << "  No active flights in airspace\n";
    }
    else {
        for (int f = 0; f < flightCount; f++) {
            Flight* flight = flights[f];
            if (flight && flight->inAir && !flight->crashed) {
                Node* node = graph->getNode(flight->nodeIndex);
                std::cout << "  " << std::setw(12) << flight->id
                    << " | Fuel: " << std::setw(3) << flight->fuel_percent << "% "
                    << "| Priority: " << flight->priority
                    << " | Position: " << (node ? node->id : "???")
                    << " (" << (node ? std::to_string(node->x) : "?") << ","
                    << (node ? std::to_string(node->y) : "?") << ")\n";
            }
        }
    }

    delete[] flights;
}