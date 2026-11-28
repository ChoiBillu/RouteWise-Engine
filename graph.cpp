#include "graph.h"
using namespace std;

Graph::Graph() {
    capacity = 4;
    count = 0;
    roadCount = 0;
    names = new string[capacity];
    adjacencyList = new Edge * [capacity]();
    matrix = new int* [capacity];
    for (int i = 0; i < capacity; i++) {
        matrix[i] = new int[capacity]();
    }
}

Graph::~Graph() {
    for (int i = 0; i < capacity; i++) {
        Edge* edge = adjacencyList[i];
        while (edge != nullptr) {
            Edge* next = edge->next;
            delete edge;
            edge = next;
        }
        delete[] matrix[i];
    }
    delete[] matrix;
    delete[] adjacencyList;
    delete[] names;
}

void Graph::grow() {
    int oldCapacity = capacity;
    capacity *= 2;
    string* nextNames = new string[capacity];
    Edge** nextList = new Edge * [capacity]();
    int** nextMatrix = new int* [capacity];
    for (int i = 0; i < capacity; i++) {
        nextMatrix[i] = new int[capacity]();
    }
    for (int i = 0; i < count; i++) {
        nextNames[i] = names[i];
        nextList[i] = adjacencyList[i];
        for (int j = 0; j < count; j++) {
            nextMatrix[i][j] = matrix[i][j];
        }
    }
    for (int i = 0; i < oldCapacity; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
    delete[] adjacencyList;
    delete[] names;
    names = nextNames;
    adjacencyList = nextList;
    matrix = nextMatrix;
}

bool Graph::valid(int index) const {
    return index >= 0 && index < count;
}

int Graph::findLocation(const string& name) const {
    for (int i = 0; i < count; i++) {
        if (names[i] == name) {
            return i;
        }
    }
    return -1;
}

int Graph::addLocation(const string& name) {
    if (name.empty() || findLocation(name) != -1) {
        return -1;
    }
    if (count == capacity) {
        grow();
    }
    names[count] = name;
    return count++;
}

void Graph::setEdge(int source, int destination, int weight) {
    Edge* edge = adjacencyList[source];
    Edge* previous = nullptr;
    while (edge != nullptr && edge->destination < destination) {
        previous = edge;
        edge = edge->next;
    }
    if (edge != nullptr && edge->destination == destination) {
        edge->weight = weight;
        return;
    }
    Edge* next = new Edge;
    next->destination = destination;
    next->weight = weight;
    next->next = edge;