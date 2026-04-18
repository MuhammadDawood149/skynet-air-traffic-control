#ifndef GRAPH_H
#define GRAPH_H

#include <string>
using namespace std;

class Edge {
public:
    int to;
    int weight;
    Edge* next;

    Edge(int t, int w) : to(t), weight(w), next(nullptr) {}
};

class Node {
public:
    string id;
    int x;
    int y;
    bool isAirport;
    string name;
    Edge* head;

    Node() : id(""), x(0), y(0), isAirport(false), head(nullptr), name("") {}
    Node(const string& _id, int _x, int _y, bool _isAirport, const string& _name)
        : id(_id), x(_x), y(_y), isAirport(_isAirport), head(nullptr), name(_name) {
    }
};

class PathNode {
public:
    int nodeIndex;
    PathNode* next;

    PathNode(int idx) : nodeIndex(idx), next(nullptr) {}
};

class Graph {
private:
    Node* nodes;
    int nodeCount;
    int capacity;
    bool* occupied;

    void expandCapacity();
    int calculateDistance(int from, int to);

public:
    Graph();
    ~Graph();

    int addNode(const string& id, int x, int y, bool isAirport);
    void addEdge(int from, int to, int weight);
    PathNode* findNearestAirportDijkstra(int startNode, bool occupancyAware = false);
    bool isOccupied(int nodeIndex);
    void setOccupied(int nodeIndex, bool status);
    int getNodeCount() const;
    Node* getNode(int index);
    int findNodeIndex(const string& id);
    void clearPath(PathNode* path);
};

#endif
