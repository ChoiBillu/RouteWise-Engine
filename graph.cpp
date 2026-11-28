#include "graph.h"
using namespace std;

Graph::Graph() 
{
    capacity = 4;
    count = 0;
    roadCount = 0;
    names = new string[capacity];
    adjacencyList = new Edge * [capacity]();
    matrix = new int* [capacity];
    for (int i = 0; i < capacity; i++)
    {
        matrix[i] = new int[capacity]();
    }
}

Graph::~Graph()
{
    for (int i = 0; i < capacity; i++)
    {
        Edge* edge = adjacencyList[i];
        //delete the edges of each location
        while (edge != nullptr)
        {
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

//increase the capacity of graph when it becomes full
void Graph::grow()
{
    int oldCapacity = capacity;
    capacity *= 2;
    string* nextNames = new string[capacity];
    Edge** nextList = new Edge * [capacity]();
    int** nextMatrix = new int* [capacity];
    for (int i = 0; i < capacity; i++) 
    {
        nextMatrix[i] = new int[capacity]();
    }
    for (int i = 0; i < count; i++) 
    {
        nextNames[i] = names[i];
        nextList[i] = adjacencyList[i];
        for (int j = 0; j < count; j++) 
        {
            nextMatrix[i][j] = matrix[i][j];
        }
    }

    for (int i = 0; i < oldCapacity; i++)
    {
        delete[] matrix[i];
    }
    delete[] matrix;
    delete[] adjacencyList;
    delete[] names;
    names = nextNames;
    adjacencyList = nextList;
    matrix = nextMatrix;
}

// check the whether the index given is valid
bool Graph::valid(int index) const
{
    return index >= 0 && index < count;
}

int Graph::findLocation(const string& name) const
{
    int i = 0;
    while (i < count)
    {
        if (names[i] == name)
        {
            return i;
        }
        i++;
    }
    return -1;
}

// add a new location 
int Graph::addLocation(const string& name)
{
    if (name.empty() || findLocation(name) != -1) {
        return -1;
    }
    if (count == capacity) {
        grow();
    }
    names[count] = name;
    return count++;
}

// insert an edge in list in sorted order
void Graph::setEdge(int source, int destination, int weight)
{
    Edge* edge = adjacencyList[source];
    Edge* previous = nullptr;
    while (edge != nullptr && edge->destination < destination) 
    {
        previous = edge;
        edge = edge->next;
    }
    if (edge != nullptr && edge->destination == destination)
    {
        edge->weight = weight;
        return;
    }
    Edge* next = new Edge;
    next->destination = destination;
    next->weight = weight;
    next->next = edge;
    if (previous == nullptr)
    {
        adjacencyList[source] = next;
    }
    else
    {
        previous->next = next;
    }
}

// add a new road between 2 locations in both directions
bool Graph::addRoad(int source, int destination, int weight) 
{
    if (!valid(source) || !valid(destination) || source == destination || weight <= 0)
    {
        return false;
    }
    if (matrix[source][destination] == 0) 
    {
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

void Graph::displayLocations() const 
{
    cout << "ID\tLocation" << endl;
    for (int i = 0; i < count; i++)
    {
        cout << i + 1 << "\t" << names[i] << endl;
    }
}

void Graph::display() const
{
    displayLocations();
    cout << endl << "Adjacency List (km)" << endl;
    for (int i = 0; i < count; i++)
    {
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

// display the road network in visual fromat
void Graph::displayVisual() const
{
    if (count == 0) 
    {
        cout << "No locations available." << endl;
        return;
    }

    int* levels = new int[count];
    int* levelCounts = new int[count]();
    int* xCoordinates = new int[count];
    int* labelWidths = new int[count];
    int maxLevel = -1;
    int maxWidth = 9;
    for (int i = 0; i < count; i++) {
        levels[i] = -1;
        labelWidths[i] = static_cast<int>(names[i].size()) + 2;
        if (labelWidths[i] < 9) {
            labelWidths[i] = 9;
        }
        if (labelWidths[i] > maxWidth) {
            maxWidth = labelWidths[i];
        }
    }

    int firstRoot = findLocation("Warehouse");
    if (firstRoot == -1) {
        firstRoot = 0;
    }
    for (int pass = 0; pass < count; pass++) {
        int root = (firstRoot + pass) % count;
        if (levels[root] != -1) {
            continue;
        }
        Queue<int> queue;
        levels[root] = ++maxLevel;
        queue.enqueue(root);
        int current;
        while (queue.dequeue(current)) {
            levelCounts[levels[current]]++;
            Edge* edge = adjacencyList[current];
            while (edge != nullptr) {
                int next = edge->destination;
                if (levels[next] == -1) {
                    levels[next] = levels[current] + 1;
                    if (levels[next] > maxLevel) {
                        maxLevel = levels[next];
                    }
                    queue.enqueue(next);
                }
                edge = edge->next;
            }
        }
    }

    int widestLevel = 1;
    for (int i = 0; i <= maxLevel; i++) {
        if (levelCounts[i] > widestLevel) {
            widestLevel = levelCounts[i];
        }
    }
    int spacing = maxWidth + 12;
    long long proposedWidth = static_cast<long long>(widestLevel) * spacing + 10;
    long long proposedHeight = static_cast<long long>(maxLevel + 1) * 9 + 8;
    bool drawMap = proposedWidth <= 240 && proposedHeight <= 180;
    int* drawn = new int[roadCount]();
    int* sources = new int[roadCount];
    int* destinations = new int[roadCount];
    int roadIndex = 0;
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (matrix[i][j] > 0) {
                sources[roadIndex] = i;
                destinations[roadIndex] = j;
                roadIndex++;
            }
        }
    }

    cout << endl << "Visual Road Network" << endl;
    if (drawMap) {
        int width = static_cast<int>(proposedWidth);
        int height = static_cast<int>(proposedHeight);
        int cells = width * height;
        char** canvas = new char* [height];
        int* masks = new int[cells]();
        int* owners = new int[cells];
        int* portDirections = new int[cells];
        int* roadOwners = new int[cells];
        int* levelPositions = new int[maxLevel + 1]();
        int* parents = new int[cells * 4];
        int* distances = new int[cells * 4];
        int* penalties = new int[cells * 4];
        int* pending = new int[cells * 4];
        int rowStep[4] = { -1, 0, 1, 0 };
        int colStep[4] = { 0, 1, 0, -1 };
        for (int y = 0; y < height; y++) {
            canvas[y] = new char[width];
            for (int x = 0; x < width; x++) {
                canvas[y][x] = ' ';
                int cell = y * width + x;
                owners[cell] = -1;
                portDirections[cell] = -1;
                roadOwners[cell] = -1;
            }
        }

        for (int i = 0; i < count; i++) {
            int level = levels[i];
            int center = (width - levelCounts[level] * spacing) / 2;
            center += levelPositions[level]++ * spacing + spacing / 2;
            int x = center - labelWidths[i] / 2;
            int y = 4 + level * 9;
            xCoordinates[i] = x;
            string label = "[" + names[i];
            while (static_cast<int>(label.size()) < labelWidths[i] - 1) {
                label += ' ';
            }
            label += ']';
            for (int k = 0; k < labelWidths[i]; k++) {
                int column = x + k;
                canvas[y][column] = label[k];
                masks[y * width + column] = -1;
                owners[(y - 1) * width + column] = i;
                owners[(y + 1) * width + column] = i;
                if (k > 0 && k < labelWidths[i] - 1 && k % 2 == 1) {
                    portDirections[(y - 1) * width + column] = 0;
                    portDirections[(y + 1) * width + column] = 2;
                }
            }
            owners[y * width + x - 1] = i;
            portDirections[y * width + x - 1] = 3;
            owners[y * width + x + labelWidths[i]] = i;
            portDirections[y * width + x + labelWidths[i]] = 1;
        }

        for (int edgeIndex = 0; edgeIndex < roadCount; edgeIndex++) {
            int source = sources[edgeIndex];
            int destination = destinations[edgeIndex];
            int head = 0;
            int tail = 0;
            int finish = -1;
            int bestDistance = cells * 4 + 1;
            int bestPenalty = 0;
            for (int state = 0; state < cells * 4; state++) {
                parents[state] = -2;
            }
            for (int cell = 0; cell < cells; cell++) {
                if (owners[cell] == source && portDirections[cell] != -1 && masks[cell] == 0) {
                    int state = cell * 4 + portDirections[cell];
                    parents[state] = -1;
                    distances[state] = 0;
                    int center = xCoordinates[source] + labelWidths[source] / 2;
                    int offset = cell % width - center;
                    penalties[state] = offset < 0 ? -offset : offset;
                    pending[tail++] = state;
                }
            }
            while (head < tail) {
                int state = pending[head++];
                int cell = state / 4;
                int incoming = state % 4;
                if (distances[state] + 1 > bestDistance) {
                    break;
                }
                int y = cell / width;
                int x = cell % width;
                for (int direction = 0; direction < 4; direction++) {
                    if (direction == (incoming + 2) % 4) {
                        continue;
                    }
                    if ((masks[cell] != 0 || owners[cell] != -1) && direction != incoming) {
                        continue;
                    }
                    int nextY = y + rowStep[direction];
                    int nextX = x + colStep[direction];
                    if (nextY < 1 || nextY >= height - 1 || nextX < 1 || nextX >= width - 1) {
                        continue;
                    }
                    int nextCell = nextY * width + nextX;
                    int nextState = nextCell * 4 + direction;
                    if (masks[nextCell] < 0) {
                        continue;
                    }
                    int nextDistance = distances[state] + 1;
                    int nextPenalty = penalties[state] + (incoming == direction ? 0 : 20);
                    if (masks[nextCell] != 0) {
                        nextPenalty += 5;
                    }
                    if (owners[nextCell] != -1) {
                        if (owners[nextCell] == destination && masks[nextCell] == 0 &&
                            portDirections[nextCell] == (direction + 2) % 4) {
                            int center = xCoordinates[destination] + labelWidths[destination] / 2;
                            int offset = nextX - center;
                            nextPenalty += offset < 0 ? -offset : offset;
                            if (parents[nextState] == -2 || nextDistance < distances[nextState] ||
                                (nextDistance == distances[nextState] && nextPenalty < penalties[nextState])) {
                                parents[nextState] = state;
                                distances[nextState] = nextDistance;
                                penalties[nextState] = nextPenalty;
                            }
                            if (nextDistance < bestDistance ||
                                (nextDistance == bestDistance && nextPenalty < bestPenalty)) {
                                finish = nextState;
                                bestDistance = nextDistance;
                                bestPenalty = nextPenalty;
                            }
                        }
                        continue;
                    }
                    int crossingMask = direction % 2 == 0 ? 10 : 5;
                    if (masks[nextCell] != 0 && masks[nextCell] != crossingMask) {
                        continue;
                    }
                    if (parents[nextState] == -2) {
                        parents[nextState] = state;
                        distances[nextState] = nextDistance;
                        penalties[nextState] = nextPenalty;
                        pending[tail++] = nextState;
                    }
                    else if (distances[nextState] == nextDistance && nextPenalty < penalties[nextState]) {
                        parents[nextState] = state;
                        penalties[nextState] = nextPenalty;
                    }
                }
            }
            if (finish == -1) {
                continue;
            }
            int state = finish;
            int outgoing = (portDirections[finish / 4] + 2) % 4;
            while (state != -1) {
                int cell = state / 4;
                int incoming = state % 4;
                int mask = (1 << ((incoming + 2) % 4)) | (1 << outgoing);
                if (masks[cell] == 0) {
                    roadOwners[cell] = edgeIndex;
                }
                else {
                    roadOwners[cell] = -2;
                }
                masks[cell] |= mask;
                outgoing = incoming;
                state = parents[state];
            }
            drawn[edgeIndex] = 1;
        }

        for (int cell = 0; cell < cells; cell++) {
            int mask = masks[cell];
            char symbol = ' ';
            if (mask == 5) {
                symbol = '|';
            }
            else if (mask == 10) {
                symbol = '-';
            }
            else if (mask == 15) {
                symbol = 'x';
            }
            else if (mask > 0) {
                symbol = '+';
            }
            if (mask > 0) {
                canvas[cell / width][cell % width] = symbol;
            }
        }

        for (int edgeIndex = 0; edgeIndex < roadCount; edgeIndex++) {
            if (drawn[edgeIndex] == 0) {
                continue;
            }
            string weight = "(" + to_string(matrix[sources[edgeIndex]][destinations[edgeIndex]]) + ")";
            int length = static_cast<int>(weight.size());
            bool labeled = false;
            for (int y = 1; y < height - 1 && !labeled; y++) {
                for (int x = 1; x + length < width - 1 && !labeled; x++) {
                    bool fits = true;
                    for (int k = -1; k <= length; k++) {
                        int cell = y * width + x + k;
                        if (roadOwners[cell] != edgeIndex || masks[cell] != 10 || canvas[y][x + k] != '-') {
                            fits = false;
                            break;
                        }
                    }
                    if (fits) {
                        for (int k = 0; k < length; k++) {
                            canvas[y][x + k] = weight[k];
                        }
                        labeled = true;
                    }
                }
            }
            for (int y = 2; y < height - 2 && !labeled; y++) {
                for (int x = 2; x < width - 2 && !labeled; x++) {
                    int cell = y * width + x;
                    if (roadOwners[cell] != edgeIndex || masks[cell] != 5 ||
                        masks[cell - width] != 5 || masks[cell + width] != 5) {
                        continue;
                    }
                    for (int side = 0; side < 2 && !labeled; side++) {
                        int start = side == 0 ? x + 1 : x - length;
                        if (start < 1 || start + length >= width - 1) {
                            continue;
                        }
                        bool fits = true;
                        for (int k = 0; k < length; k++) {
                            int labelCell = y * width + start + k;
                            if (canvas[y][start + k] != ' ' || owners[labelCell] != -1) {
                                fits = false;
                                break;
                            }
                        }
                        if (fits) {
                            for (int k = 0; k < length; k++) {
                                canvas[y][start + k] = weight[k];
                            }
                            labeled = true;
                        }
                    }
                }
            }
            if (labeled) {
                drawn[edgeIndex] = 2;
            }
        }

        int top = height;
        int bottom = -1;
        int left = width;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (canvas[y][x] != ' ') {
                    if (y < top) {
                        top = y;
                    }
                    bottom = y;
                    if (x < left) {
                        left = x;
                    }
                }
            }
        }
        for (int y = top; y <= bottom; y++) {
            int last = width - 1;
            while (last >= 0 && canvas[y][last] == ' ') {
                last--;
            }
            for (int x = left; x <= last; x++) {
                cout << canvas[y][x];
            }
            cout << endl;
        }
        for (int y = 0; y < height; y++) {
            delete[] canvas[y];
        }
        delete[] canvas;
        delete[] masks;
        delete[] owners;
        delete[] portDirections;
        delete[] roadOwners;
        delete[] levelPositions;
        delete[] parents;
        delete[] distances;
        delete[] penalties;
        delete[] pending;
        cout << "Legend: [Location]  - | roads  + turn  x crossing (not a junction)" << endl;
        cout << "Distances in parentheses are in km." << endl;
    }
    else {
        cout << "Network is too large for a readable console map." << endl;
        displayLocations();
    }

    cout << endl << "Road Connections (km)" << endl;
    for (int i = 0; i < roadCount; i++) {
        int source = sources[i];
        int destination = destinations[i];
        cout << "[" << names[source] << "]---(" << matrix[source][destination]
            << ")---[" << names[destination] << "]";
        if (drawMap && drawn[i] == 0) {
            cout << "\tNot drawn on map";
        }
        else if (drawMap && drawn[i] == 1) {
            cout << "\tDistance not labeled on map";
        }
        cout << endl;
    }
    if (roadCount == 0) {
        cout << "No roads available." << endl;
    }
    delete[] levels;
    delete[] levelCounts;
    delete[] xCoordinates;
    delete[] labelWidths;
    delete[] drawn;
    delete[] sources;
    delete[] destinations;
}

// to visit locations level by level
void Graph::bfs(int source, int destination) const
{
    if (!valid(source) || !valid(destination))
    {
        return;
    }

    bool* visited = new bool[count]();
    Queue<int> queue;

    visited[source] = true;
    queue.enqueue(source);

    int current;
    bool first = true;

    cout << "BFS: ";
    while (queue.dequeue(current))
    {
        if (first)
        {
            first = false;
        }
        else
        {
            cout << " -> ";
        }
        cout << names[current];
        Edge* edge = adjacencyList[current];
        while (edge != nullptr)
        {
            int next = edge->destination;
            if (visited[next] == false)
            {
                visited[next] = true;
                queue.enqueue(next);
            }
            edge = edge->next;
        }
    }
    cout << endl;
    cout << "Target reachable: " << (visited[destination] ? "Yes" : "No") << endl;
    delete[] visited;
}


// recursive function to visit all connected locations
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

// dfs starting from the selected location
void Graph::dfs(int source, int destination) const
{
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

// shortest path using dijkstra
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

// minimum spanning tree using prim's algorithm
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
