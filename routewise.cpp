#include "routewise.h"
using namespace std;

RouteWise::RouteWise() 
{
    running = true;
    nextSequence = 1;
    storageReady = false;
    dirty = false;
    openStorage();
}

RouteWise::~RouteWise()
{
    Snapshot* snapshot = nullptr;
    while (undoStack.pop(snapshot)) 
    {
        delete snapshot;
    }
}

// Read non-empty text input and remove extra spaces from both ends.
string RouteWise::readText(const string& prompt) 
{
    while (running) {
        cout << prompt;
        string value;
        if (!getline(cin, value)) {
            running = false;
            return "";
        }
        string::size_type first = 0;
        while (first < value.size() && (value[first] == ' ' || value[first] == '\t' || value[first] == '\r')) {
            first++;
        }
        string::size_type last = value.size();
        while (last > first && (value[last - 1] == ' ' || value[last - 1] == '\t' || value[last - 1] == '\r')) {
            last--;
        }
        if (last > first) {
            return value.substr(first, last - first);
        }
        cout << "Input cannot be empty." << endl;
    }
    return "";
}

// Validate integer input and make sure it falls within the given range
int RouteWise::readInt(const string& prompt, int minimum, int maximum)
{
    while (running) 
    {
        string input = readText(prompt);
        if (!running)
        {
            return -1;
        }
        long long value = 0;
        bool valid = true;
        for (string::size_type i = 0; i < input.size(); i++) 
        {
            if (input[i] < '0' || input[i] > '9')
            {
                valid = false;
                break;
            }
            value = value * 10 + input[i] - '0';
            if (value > maximum)
            {
                valid = false;
                break;
            }
        }
        if (valid && value >= minimum) 
        {
            return static_cast<int>(value);
        }
        cout << "Enter a whole number from " << minimum << " to " << maximum << "." << endl;
    }
    return -1;
}

// Read and validate a positive parcel weight, including decimal values
double RouteWise::readWeight() 
{
    while (running) 
    {
        string input = readText("Weight (kg): ");
        if (!running)
        {
            return -1;
        }
        double value = 0;
        double place = 0.1;
        bool decimal = false;
        bool digit = false;
        bool valid = true;
        for (string::size_type i = 0; i < input.size(); i++) 
        {
            char current = input[i];
            if (current == '.' && !decimal) 
            {
                decimal = true;
            }
            else if (current >= '0' && current <= '9')
            {
                digit = true;
                if (decimal) 
                {
                    value += (current - '0') * place;
                    place *= 0.1;
                }
                else
                    value = value * 10 + current - '0';
                if (value > 1000000)
                {
                    valid = false;
                    break;
                }
            }
            else
            {
                valid = false;
                break;
            }
        }
        if (valid && digit && value > 0) 
        {
            return value;
        }
        cout << "Enter a positive weight up to 1000000 kg." << endl;
    }
    return -1;
}

// Display available locations and return the selected location index
int RouteWise::selectLocation(const string& prompt)
{
    if (graph.size() == 0)
    {
        cout << "No locations available." << endl;
        return -1;
    }
    int choice = readInt(prompt, 1, graph.size());
    if (!running)
    {
        return -1;
    }
    return choice - 1;
}

// Get the source and destination locations for a delivery route
bool RouteWise::selectPair(int& source, int& destination) 
{
    graph.displayLocations();
    source = selectLocation("Source location ID: ");
    if (source == -1) 
    {
        return false;
    }
    destination = selectLocation("Destination location ID: ");
    return destination != -1;
}

// Find a parcel using its tracking ID through the hash table
Parcel* RouteWise::selectParcel()
{
    int trackingId = readInt("Tracking ID: ", 1, 2147483647);
    if (!running)
    {
        return nullptr;
    }
    Parcel* parcel = hashTable.search(trackingId);
    if (parcel == nullptr)
    {
        cout << "Parcel not found." << endl;
    }
    return parcel;
}

// Validate parcel details before adding it to the records
Parcel* RouteWise::createParcel(int trackingId, int customerId, int source, int destination, double weight, int priority) {
    if (hashTable.search(trackingId) != nullptr || records.findCustomer(customerId) == nullptr || source < 0 || source >= graph.size() || destination < 0 || destination >= graph.size() || source == destination || weight <= 0 || priority < 1 || priority > 5)
    {
        return nullptr;
    }
    Parcel* parcel = records.addParcel(trackingId, customerId, graph.getName(source), graph.getName(destination), weight, priority);

    if (parcel == nullptr)
    {
        return nullptr;
    }
    if (!hashTable.insert(parcel))
    {
        records.removeParcel(trackingId);
        return nullptr;
    }
    bst.insert(parcel);
    avl.insert(parcel);
    return parcel;
}

// Save the current parcel and delivery system state before an operation
// (Store the current queue and heap contents so they can be restored during undo)
void RouteWise::saveSnapshot(Parcel* parcel)
{
    Snapshot* snapshot = new Snapshot;
    snapshot->parcel = parcel;
    snapshot->previousStatus = parcel->status;
    snapshot->previousPriority = parcel->priority;
    snapshot->nextSequence = nextSequence;
    snapshot->normalCount = normalQueue.size();
    snapshot->urgentCount = urgentHeap.size();
    snapshot->historyCount = history.size();
    snapshot->normalItems = new DeliveryRequest[snapshot->normalCount];
    snapshot->urgentItems = new DeliveryRequest[snapshot->urgentCount];
    normalQueue.copyTo(snapshot->normalItems);
    urgentHeap.copyTo(snapshot->urgentItems);
    undoStack.push(snapshot);
}

// Add a delivery request to the normal queue or urgent priority heap
void RouteWise::enqueueParcel(Parcel* parcel, bool urgent, int priority, bool remember)
{
    if (remember) 
    {
        saveSnapshot(parcel);
    }
    DeliveryRequest request;
    request.parcel = parcel;
    request.priority = priority;
    request.arrivalSequence = nextSequence++;
    parcel->priority = priority;
    if (urgent)
    {
        urgentHeap.push(request);
        parcel->status = "Pending Urgent";
    }
    else 
    {
        normalQueue.enqueue(request);
        parcel->status = "Pending Normal";
    }
}

void RouteWise::initialize() 
{
    graph.addLocation("Warehouse");
    graph.addLocation("City Center");
    graph.addLocation("University");
    graph.addLocation("Hospital");
    graph.addLocation("Airport");
    graph.addLocation("Railway Station");
    graph.addLocation("Industrial Area");
    graph.addLocation("Residential Area");
    graph.addRoad(0, 1, 5);
    graph.addRoad(0, 6, 8);
    graph.addRoad(0, 5, 10);
    graph.addRoad(1, 2, 6);
    graph.addRoad(1, 3, 4);
    graph.addRoad(1, 5, 3);
    graph.addRoad(2, 4, 7);
    graph.addRoad(2, 7, 5);
    graph.addRoad(3, 7, 4);
    graph.addRoad(3, 4, 12);
    graph.addRoad(4, 6, 14);
    graph.addRoad(5, 6, 6);
    graph.addRoad(6, 7, 9);

}

void RouteWise::showMenu() const 
{
    cout << endl << "RouteWise Delivery System" << endl << endl;
    cout << "1.\tRegister Customer" << endl;
    cout << "2.\tRegister Parcel" << endl;
    cout << "3.\tSearch Parcel" << endl;
    cout << "4.\tAdd Normal Delivery Request" << endl;
    cout << "5.\tAdd Urgent Delivery Request" << endl;
    cout << "6.\tProcess Next Delivery" << endl;
    cout << "7.\tMark Parcel as Delivered" << endl;
    cout << "8.\tUndo Last Operation" << endl;
    cout << "9.\tDisplay Pending Deliveries" << endl;
    cout << "10.\tDisplay Parcel Records" << endl;
    cout << "11.\tDisplay City Network" << endl;
    cout << "12.\tBFS Network Traversal" << endl;
    cout << "13.\tDFS Network Traversal" << endl;
    cout << "14.\tFind Shortest Delivery Route" << endl;
    cout << "15.\tGenerate Minimum Delivery Network" << endl;
    cout << "16.\tCompare BST and AVL Performance" << endl;
    cout << "17.\tDisplay System Statistics" << endl;
    cout << "18.\tExit" << endl << endl;
}

// Register a customer after checking that the customer ID is unique.
void RouteWise::registerCustomer()
{
    int customerId = readInt("Customer ID: ", 1, 2147483647);
    if (!running) {
        return;
    }
    if (records.findCustomer(customerId) != nullptr)
    {
        cout << "Customer ID already exists." << endl;
        return;
    }
    string name = readText("Customer name: ");
    string phoneNumber = readText("Phone number: ");
    string address = readText("Address: ");
    if (!running) {
        return;
    }
    records.addCustomer(customerId, name, phoneNumber, address);
    cout << "Customer registered successfully." << endl;
    saveData();
}

// Register a parcel after validating its customer, route, weight and priority
void RouteWise::registerParcel()
{
    int trackingId = readInt("Tracking ID: ", 1, 2147483647);
    if (!running) 
    {
        return;
    }
    if (hashTable.search(trackingId) != nullptr) 
    {
        cout << "Tracking ID already exists." << endl;
        return;
    }
    int customerId = readInt("Customer ID: ", 1, 2147483647);
    if (!running) 
    {
        return;
    }
    if (records.findCustomer(customerId) == nullptr) 
    {
        cout << "Customer not found. Register the customer first." << endl;
        return;
    }
    int source = -1;
    int destination = -1;
    if (!selectPair(source, destination)) {
        return;
    }
    if (source == destination)
    {
        cout << "Source and destination must be different." << endl;
        return;
    }
    double weight = readWeight();
    int priority = readInt("Priority (1-5): ", 1, 5);
    if (!running) 
    {
        return;
    }
    if (createParcel(trackingId, customerId, source, destination, weight, priority) != nullptr) {
        cout << "Parcel registered successfully. Add a delivery request to schedule it." << endl;
        saveData();
    }
}

void RouteWise::searchParcel() 
{
    Parcel* parcel = selectParcel();
    if (parcel == nullptr) {
        return;
    }
    cout << "Parcel found using hash table." << endl;
    displayParcelHeader();
    displayParcel(parcel);
    Customer* customer = records.findCustomer(parcel->customerId);

    if (customer == nullptr)
    {
        cout << "Customer record not found." << endl;
        return;
    }
    cout << "Customer:\t" << customer->name << endl;
    cout << "Phone:\t\t" << customer->phoneNumber << endl;
    cout << "Address:\t" << customer->address << endl;
}

// Schedule a registered parcel as either a normal or urgent delivery request
void RouteWise::addRequest(bool urgent)
{
    Parcel* parcel = selectParcel();
    if (parcel == nullptr)
    {
        return;
    }
    if (parcel->status != "Registered") 
    {
        cout << "Only registered parcels can be scheduled. Parcel is " << parcel->status << "." << endl;
        return;
    }
    int priority = 1;
    if (urgent) {
        cout << "Registered priority: " << parcel->priority << endl;
        priority = readInt("Urgent priority (1-5): ", 1, 5);
        if (!running) {
            return;
        }
    }
    enqueueParcel(parcel, urgent, priority, true);
    cout << "Delivery request added." << endl;
    saveData();
}

// Select the next delivery, giving urgent requests priority over normal requests
void RouteWise::processNext() 
{
    DeliveryRequest request;
    bool urgent = urgentHeap.peek(request);
    if (!urgent && !normalQueue.peek(request))
    {
        cout << "No pending deliveries." << endl;
        return;
    }
    if (request.parcel == nullptr)
    {
        cout << "Invalid delivery request." << endl;
        return;
    }
    int source = graph.findLocation(request.parcel->source);
    int destination = graph.findLocation(request.parcel->destination);
    if (source == -1 || destination == -1)
    {
        cout << "Source or destination location not found." << endl;
        return;
    }
    cout << "Next parcel: " << request.parcel->trackingId << endl;
    if (!graph.shortestPath(source, destination))
    {
        cout << "Dispatch blocked. Connect the locations first." << endl;
        return;
    }
    saveSnapshot(request.parcel);
    if (urgent) 
    {
        urgentHeap.pop(request);
    }
    else 
        normalQueue.dequeue(request);
    
    request.parcel->status = "Dispatched";
    history.append(request.parcel->trackingId, request.parcel->status);
    cout << "Parcel " << request.parcel->trackingId << " dispatched successfully." << endl;
    saveData();
}

void RouteWise::markDelivered() 
{
    Parcel* parcel = selectParcel();
    if (parcel == nullptr) {
        return;
    }
    if (parcel->status != "Dispatched") 
    {
        cout << "Only dispatched parcels can be marked as delivered." << endl;
        return;
    }
    saveSnapshot(parcel);
    parcel->status = "Delivered";
    history.append(parcel->trackingId, parcel->status);
    cout << "Parcel " << parcel->trackingId << " marked as delivered." << endl;
    saveData();
}

// Undo the most recent operation using the snapshot stored on the stack
// Restore the parcel's previous status and priority,restore the previous delivery request order
// and history size, release the snapshot after restoring the saved information.
void RouteWise::undo()
{
    Snapshot* snapshot = nullptr;
    if (!undoStack.pop(snapshot))
    {
        cout << "No operation to undo." << endl;
        return;
    }
    snapshot->parcel->status = snapshot->previousStatus;
    snapshot->parcel->priority = snapshot->previousPriority;
    nextSequence = snapshot->nextSequence;
    normalQueue.restore(snapshot->normalItems, snapshot->normalCount);
    urgentHeap.restore(snapshot->urgentItems, snapshot->urgentCount);
    history.restore(snapshot->historyCount);
    cout << "Operation undone. Parcel " << snapshot->parcel->trackingId << " restored to " << snapshot->previousStatus << "." << endl;
    delete snapshot;
    saveData();
}

// Display urgent deliveries in priority order and normal deliveries in FIFO order
void RouteWise::displayPending() const 
{
    cout << "Urgent Deliveries (dispatch order)" << endl;
    cout << "Tracking ID\tPriority\tArrival" << endl;
    if (urgentHeap.size() == 0) {
        cout << "No urgent deliveries." << endl;
    }
    DeliveryRequest* urgentItems = new DeliveryRequest[urgentHeap.size()];
    urgentHeap.copyTo(urgentItems);
    DeliveryHeap copy;
    copy.restore(urgentItems, urgentHeap.size());
    delete[] urgentItems;
    DeliveryRequest request;
    while (copy.pop(request)) {
        cout << request.parcel->trackingId << "\t\t" << request.priority << "\t\t" << request.arrivalSequence << endl;
    }
    cout << endl << "Normal Deliveries (FIFO order)" << endl;
    cout << "Tracking ID\tPriority\tArrival" << endl;
    if (normalQueue.size() == 0) {
        cout << "No normal deliveries." << endl;
    }
    DeliveryRequest* normalItems = new DeliveryRequest[normalQueue.size()];
    normalQueue.copyTo(normalItems);
    for (int i = 0; i < normalQueue.size(); i++)
    {
        request = normalItems[i];
        cout << request.parcel->trackingId << "\t\t" << request.priority << "\t\t" << request.arrivalSequence << endl;
    }
    delete[] normalItems;
}

void RouteWise::displayRecords()
{
    cout << "1.\tBST in-order traversal" << endl;
    cout << "2.\tAVL in-order traversal" << endl;
    cout << "3.\tRegistration order" << endl;
    int choice = readInt("Select display order: ", 1, 3);
    if (!running) {
        return;
    }
    displayParcelHeader();
    if (choice == 1) {
        bst.inOrder();
    }
    else if (choice == 2) {
        avl.inOrder();
    }
    else {
        for (int i = 0; i < records.getParcelCount(); i++)
        {
            displayParcel(records.getParcel(i));
        }
    }
}

void RouteWise::networkMenu()
{
    graph.display();
    while (running)
    {
        cout << endl << "City Network Options" << endl;
        cout << "1.\tAdd Location" << endl;
        cout << "2.\tAdd or Update Road" << endl;
        cout << "3.\tDisplay Network" << endl;
        cout << "4.\tDisplay Visual Network" << endl;
        cout << "5.\tReturn to Main Menu" << endl;
        int choice = readInt("Choice: ", 1, 5);
        if (!running || choice == 5)
        {
            return;
        }
        if (choice == 1)
        {
            string name = readText("Location name: ");
            if (!running) {
                return;
            }
            if (graph.addLocation(name) == -1) {
                cout << "Location already exists." << endl;
            }
            else {
                cout << "Location added." << endl;
                saveData();
            }
        }
        else if (choice == 2) {
            int source = -1;
            int destination = -1;
            if (!selectPair(source, destination)) {
                return;
            }
            if (source == destination) {
                cout << "Road endpoints must be different." << endl;
                continue;
            }
            int weight = readInt("Road distance (km): ", 1, 1000000);
            if (!running) {
                return;
            }
            if (graph.addRoad(source, destination, weight)) {
                cout << "Road saved in both graph representations." << endl;
                saveData();
            }
        }
        else if (choice == 3) {
            graph.display();
        }
        else if (choice == 4) {
            graph.displayVisual();
        }
    }
}

// Perform BFS or DFS depending on the selected traversal
void RouteWise::traverseNetwork(bool breadthFirst)
{
    int source = -1;
    int destination = -1;
    if (!selectPair(source, destination)) {
        return;
    }
    if (breadthFirst) {
        graph.bfs(source, destination);
    }
    else {
        graph.dfs(source, destination);
    }
}

// Find the shortest route between the selected source and destination
void RouteWise::findRoute() 
{
    int source = -1;
    int destination = -1;
    if (selectPair(source, destination))
    {
        graph.shortestPath(source, destination);
    }
}

// Compare BST and AVL using their heights, node counts and search comparisons
void RouteWise::compareTrees() 
{
    cout << "Metric\t\tBST\tAVL" << endl;
    cout << "Node Count\t" << bst.size() << "\t" << avl.size() << endl;
    cout << "Height\t\t" << bst.height() << "\t" << avl.height() << endl;
    cout << "Height counts nodes on the longest root-to-leaf path." << endl;
    int trackingId = readInt("Tracking ID to compare (0 to skip): ", 0, 2147483647);
    if (!running || trackingId == 0)
    {
        return;
    }
    int bstComparisons = 0;
    int avlComparisons = 0;
    Parcel* bstResult = bst.search(trackingId, bstComparisons);
    Parcel* avlResult = avl.search(trackingId, avlComparisons);
    cout << "Comparisons\t" << bstComparisons << "\t" << avlComparisons << endl;
    cout << "Found\t\t" << (bstResult != nullptr ? "Yes" : "No") << "\t" << (avlResult != nullptr ? "Yes" : "No") << endl;
}

// Calculate and display the current delivery system statistics
void RouteWise::displayStatistics() const 
{
    int registered = 0;
    int dispatched = 0;
    int delivered = 0;
    for (int i = 0; i < records.getParcelCount(); i++)
    {
        Parcel* parcel = records.getParcel(i);
        if (parcel->status == "Registered") 
        {
            registered++;
        }
        else if (parcel->status == "Dispatched")
        {
            dispatched++;
        }
        else if (parcel->status == "Delivered")
        {
            delivered++;
        }
    }
    cout << "System Statistics" << endl;
    cout << "Customers:\t\t" << records.getCustomerCount() << endl;
    cout << "Total parcels:\t\t" << records.getParcelCount() << endl;
    cout << "Registered:\t\t" << registered << endl;
    cout << "Pending normal:\t\t" << normalQueue.size() << endl;
    cout << "Pending urgent:\t\t" << urgentHeap.size() << endl;
    cout << "Dispatched:\t\t" << dispatched << endl;
    cout << "Delivered:\t\t" << delivered << endl;
    cout << "History entries:\t" << history.size() << endl;
    cout << "Undo operations:\t" << undoStack.size() << endl;
    cout << "Locations:\t\t" << graph.size() << endl;
    cout << "Roads:\t\t\t" << graph.getRoadCount() << endl;
    cout << "Hash table entries:\t" << hashTable.getCount() << endl;
    cout << "Hash table capacity:\t" << hashTable.getCapacity() << endl;
    history.display();
}

void RouteWise::run() {
    if (!storageReady) {
        return;
    }
    while (running) {
        showMenu();
        int choice = readInt("Enter choice: ", 1, 18);
        if (!running) {
            break;
        }
        cout << endl;
        switch (choice) {
        case 1: registerCustomer(); break;
        case 2: registerParcel(); break;
        case 3: searchParcel(); break;
        case 4: addRequest(false); break;
        case 5: addRequest(true); break;
        case 6: processNext(); break;
        case 7: markDelivered(); break;
        case 8: undo(); break;
        case 9: displayPending(); break;
        case 10: displayRecords(); break;
        case 11: networkMenu(); break;
        case 12: traverseNetwork(true); break;
        case 13: traverseNetwork(false); break;
        case 14: findRoute(); break;
        case 15: graph.minimumNetwork(); break;
        case 16: compareTrees(); break;
        case 17: displayStatistics(); break;
        case 18: running = false; break;
        }
    }
    if (dirty) {
        saveData();
    }
    if (dirty) {
        cout << "Warning: Some changes could not be saved." << endl;
    }
    cout << "RouteWise closed." << endl;
}
