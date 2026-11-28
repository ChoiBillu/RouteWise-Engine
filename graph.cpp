#include "graph.h"
using namespace std;

Graph::Graph() {
    capacity = 4;
    count = 0;
    roadCount = 0;
    names = new string[capacity];
    adjacencyList = new Edge*[capacity]();
    matrix = new int*[capacity];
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
    Edge** nextList = new Edge*[capacity]();
    int** nextMatrix = new int*[capacity];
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
    if (previous == nullptr) {
        adjacencyList[source] = next;
    }
    else {
        previous->next = next;
    }
}

bool Graph::addRoad(int source, int destination, int weight) {
    if (!valid(source) || !valid(destination) || source == destination || weight <= 0) {
        return false;
    }
    if (matrix[source][destination] == 0) {
        roadCount++;
    }
    setEdge(source, destination, weight);
    setEdge(destination, source, weight);
    matrix[source][destination] = weight;
    matrix[destination][source] = weight;
    return true;
}

const string& Graph::getName(int index) const {
    return names[index];
}

int Graph::size() const {
    return count;
}

int Graph::getRoadCount() const {
    return roadCount;
}

int Graph::getRoadWeight(int source, int destination) const {
    if (!valid(source) || !valid(destination)) {
        return 0;
    }
    return matrix[source][destination];
}

void Graph::displayLocations() const {
    cout << "ID\tLocation" << endl;
    for (int i = 0; i < count; i++) {
        cout << i + 1 << "\t" << names[i] << endl;
    }
}

void Graph::display() const {
    displayLocations();
    cout << endl << "Adjacency List (km)" << endl;
    for (int i = 0; i < count; i++) {
        cout << names[i] << ":";
        Edge* edge = adjacencyList[i];
        if (edge == nullptr) {
            cout << "\tNo roads";
        }
        while (edge != nullptr) {
            cout << "\t" << names[edge->destination] << " (" << edge->weight << ")";
            edge = edge->next;
        }
        cout << endl;
    }
    cout << endl << "Adjacency Matrix (location IDs, 0 = no road)" << endl;
    cout << "ID\t";
    for (int i = 0; i < count; i++) {
        cout << i + 1 << "\t";
    }
    cout << endl;
    for (int i = 0; i < count; i++) {
        cout << i + 1 << "\t";
        for (int j = 0; j < count; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}

void Graph::bfs(int source, int destination) const {
    if (!valid(source) || !valid(destination)) {
        return;
    }
    bool* visited = new bool[count]();
    Queue<int> queue;
    queue.enqueue(source);
    visited[source] = true;
    int current = 0;
    bool first = true;
    cout << "BFS: ";
    while (queue.dequeue(current)) {
        if (!first) {
            cout << " -> ";
        }
        cout << names[current];
        first = false;
        Edge* edge = adjacencyList[current];
        while (edge != nullptr) {
            int next = edge->destination;
            if (!visited[next]) {
                visited[next] = true;
                queue.enqueue(next);
            }
            edge = edge->next;
        }
    }
    cout << endl << "Target reachable: " << (visited[destination] ? "Yes" : "No") << endl;
    delete[] visited;
}

void Graph::dfsVisit(int current, bool* visited, bool& first) const {
    visited[current] = true;
    if (!first) {
        cout << " -> ";
    }
    cout << names[current];
    first = false;
    Edge* edge = adjacencyList[current];
    while (edge != nullptr) {
        if (!visited[edge->destination]) {
            dfsVisit(edge->destination, visited, first);
        }
        edge = edge->next;
    }
}

void Graph::dfs(int source, int destination) const {
    if (!valid(source) || !valid(destination)) {
        return;
    }
    bool* visited = new bool[count]();
    bool first = true;
    cout << "DFS: ";
    dfsVisit(source, visited, first);
    cout << endl << "Target reachable: " << (visited[destination] ? "Yes" : "No") << endl;
    delete[] visited;
}

bool Graph::shortestPath(int source, int destination, bool show) const {
    if (!valid(source) || !valid(destination)) {
        return false;
    }
    const long long infinity = 1LL << 60;
    long long* distance = new long long[count];
    int* parent = new int[count];
    bool* visited = new bool[count]();
    for (int i = 0; i < count; i++) {
        distance[i] = infinity;
        parent[i] = -1;
    }
    distance[source] = 0;
    for (int step = 0; step < count; step++) {
        int current = -1;
        for (int i = 0; i < count; i++) {
            if (!visited[i] && (current == -1 || distance[i] < distance[current])) {
                current = i;
            }
        }
        if (current == -1 || distance[current] == infinity) {
            break;
        }
        visited[current] = true;
        if (current == destination) {
            break;
        }
        Edge* edge = adjacencyList[current];
        while (edge != nullptr) {
            int next = edge->destination;
            long long candidate = distance[current] + edge->weight;
            if (!visited[next] && candidate < distance[next]) {
                distance[next] = candidate;
                parent[next] = current;
            }
            edge = edge->next;
        }
    }
    bool reachable = distance[destination] != infinity;
    if (show && reachable) {
        Stack<int> path;
        int current = destination;
        while (current != -1) {
            path.push(current);
            current = parent[current];
        }
        cout << "Recommended Route:" << endl;
        bool first = true;
        while (path.pop(current)) {
            if (!first) {
                cout << " -> ";
            }
            cout << names[current];
            first = false;
        }
        cout << endl << "Total Distance: " << distance[destination] << " km" << endl;
    }
    else if (show) {
        cout << "No route exists between the selected locations." << endl;
    }
    delete[] distance;
    delete[] parent;
    delete[] visited;
    return reachable;
}

void Graph::minimumNetwork() const {
    if (count == 0) {
        cout << "No locations available." << endl;
        return;
    }
    const long long infinity = 1LL << 60;
    long long* key = new long long[count];
    int* parent = new int[count];
    bool* visited = new bool[count]();
    for (int i = 0; i < count; i++) {
        key[i] = infinity;
        parent[i] = -1;
    }
    key[0] = 0;
    int selected = 0;
    long long total = 0;
    for (int step = 0; step < count; step++) {
        int current = -1;
        for (int i = 0; i < count; i++) {
            if (!visited[i] && (current == -1 || key[i] < key[current])) {
                current = i;
            }
        }
        if (current == -1 || key[current] == infinity) {
            break;
        }
        visited[current] = true;
        selected++;
        total += key[current];
        for (int i = 0; i < count; i++) {
            if (!visited[i] && matrix[current][i] > 0 && matrix[current][i] < key[i]) {
                key[i] = matrix[current][i];
                parent[i] = current;
            }
        }
    }
    if (selected != count) {
        cout << "Network is disconnected. A spanning tree does not exist." << endl;
    }
    else {
        cout << "Minimum Spanning Tree (Prim)" << endl;
        cout << "Source -> Destination\tDistance" << endl;
        for (int i = 0; i < count; i++) {
            if (parent[i] != -1) {
                cout << names[parent[i]] << " -> " << names[i] << "\t" << key[i] << " km" << endl;
            }
        }
        cout << "Total Minimum Network Cost: " << total << " km" << endl;
    }
    delete[] key;
    delete[] parent;
    delete[] visited;
}
