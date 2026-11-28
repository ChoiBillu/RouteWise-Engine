#ifndef ROUTEWISE_GRAPH_H
#define ROUTEWISE_GRAPH_H

#include "linear.h"
using namespace std;

class Graph {
private:
    struct Edge {
        int destination;
        int weight;
        Edge* next;
    };
    string* names;
    Edge** adjacencyList;
    int** matrix;
    int count;
    int capacity;
    int roadCount;
    void grow();
    void setEdge(int source, int destination, int weight);
    bool valid(int index) const;
    void dfsVisit(int current, bool* visited, bool& first) const;
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;
public:
    Graph();
    ~Graph();
    int addLocation(const string& name);
    bool addRoad(int source, int destination, int weight);
    int findLocation(const string& name) const;
    const string& getName(int index) const;
    int size() const;
    int getRoadCount() const;
    int getRoadWeight(int source, int destination) const;
    void displayLocations() const;
    void display() const;
    void displayVisual() const;
    void bfs(int source, int destination) const;
    void dfs(int source, int destination) const;
    bool shortestPath(int source, int destination, bool show = true) const;
    void minimumNetwork() const;
};

#endif
